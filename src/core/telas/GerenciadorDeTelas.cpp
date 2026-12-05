#include "core/telas/GerenciadorDeTelas.h"
#include "core/telas/TelaInicial.h"
#include "core/telas/TelaJogo.h"
#include "core/telas/TelaPause.h"
#include "core/telas/TelaVitoria.h"
#include "core/telas/TelaDerrota.h"
#include "core/core.h"
#include "ControlarPartida/Partida.h"

GerenciadorDeTelas::GerenciadorDeTelas(Aplicacao& app, Interface& interface)
    : m_app(app) {
    m_telas[Estado::Inicial] = std::make_unique<TelaInicial>(*this, interface);
    m_telas[Estado::Jogando] = std::make_unique<TelaJogo>(*this, interface);
    m_telas[Estado::Pausado] = std::make_unique<TelaPause>(*this, interface);
    m_telas[Estado::Vitoria] = std::make_unique<TelaVitoria>(*this, interface);
    m_telas[Estado::Derrota] = std::make_unique<TelaDerrota>(*this, interface);
}

// Retorna a tela atual (menu, jogando, pausado, vitoria, derrota)
Tela& GerenciadorDeTelas::telaAtual(){
    return *m_telas.at(m_estado);
}

void GerenciadorDeTelas::atualizar(float dt){ telaAtual().atualizar(dt); }
void GerenciadorDeTelas::tratarClique(sf::Vector2f pos){ telaAtual().tratarClique(pos); }
void GerenciadorDeTelas::tratarCliqueDireito(){ telaAtual().tratarCliqueDireito(); }
void GerenciadorDeTelas::tratarSoltar(sf::Vector2f pos){ telaAtual().tratarSoltar(pos); }
void GerenciadorDeTelas::tratarMouseMovido(sf::Vector2f pos){ telaAtual().tratarMouseMovido(pos); }
void GerenciadorDeTelas::tratarTecla(sf::Keyboard::Key tecla){ telaAtual().tratarTecla(tecla); }


void GerenciadorDeTelas::desenhar(sf::RenderWindow& janela, sf::Vector2f mouse){
    Tela& tela = telaAtual();

    // Se a tela atual for a de vitória ou derrota, desenha o jogo por trás dela
    if(tela.desenhaJogoAoFundo()){
        m_telas.at(Estado::Jogando)->desenhar(janela, mouse);
    }
    tela.desenhar(janela, mouse);
}


// Muda a tela atual para a tela correspondente ao estado 'novo'
void GerenciadorDeTelas::mudarEstado(Estado novo) {
    Partida* partida = getPartida();
    if (!partida) return;

    if (m_estado == Estado::Inicial && novo == Estado::Jogando) {
        partida->iniciarPartida();
        partida->retomarPartida();
    } else if (m_estado == Estado::Pausado && novo == Estado::Jogando) {
        partida->retomarPartida();   // volta do pause
    } else if (novo == Estado::Pausado) {
        partida->pausarPartida();    // congela a partida
    }

    telaAtual().aoSair();            // a tela que está saindo se arruma

    if (novo == Estado::Inicial) {
        partida->reiniciarPartida(); // sair para a tela inicial abandona a partida: a próxima começa do zero
        m_telas.at(Estado::Jogando)->resetar();
    }

    m_estado = novo;
}

void GerenciadorDeTelas::reiniciarPartida() {
    Partida* partida = getPartida();
    if (!partida) return;

    telaAtual().aoSair();
    partida->reiniciarPartida();     // tabuleiro vazio, saldo, núcleo e ondas do começo
    partida->iniciarPartida();       // e já começa a jogar
    m_telas.at(Estado::Jogando)->resetar();
    m_estado = Estado::Jogando;
}

// Retorna a partida atual, se houver, ou nullptr caso contrário
Partida* GerenciadorDeTelas::getPartida() const {return m_app.getPartida();}
void GerenciadorDeTelas::fechar() { m_app.fechar(); }