#include "core/telas/GerenciadorDeTelas.h"
#include "core/telas/TelaInicial.h"
#include "core/telas/TelaJogo.h"
#include "core/telas/TelaPause.h"
#include "core/telas/TelaVitoria.h"
#include "core/telas/TelaDerrota.h"
#include "core/core.h"
#include "ControlarPartida/Partida.h"
#include "core/telas/TelaComoJogar.h"
#include "core/telas/TelaMenu.h"

GerenciadorDeTelas::GerenciadorDeTelas(Aplicacao& app, Interface& interface)
    : m_app(app) {
    m_telas[Estado::Inicial] = std::make_unique<TelaInicial>(*this, interface);
    m_telas[Estado::Menu] = std::make_unique<TelaMenu>(*this, interface);
    m_telas[Estado::ComoJogar] = std::make_unique<TelaComoJogar>(*this, interface);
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

    // O jogo começa quando o jogador sai do Como jogar que abriu pela escolha de modo (Menu)
    const bool comecando = (m_estado == Estado::ComoJogar &&
                            m_origemComoJogar == Estado::Menu &&
                            novo == Estado::Jogando);

    if (comecando) {
        partida->iniciarPartida();
        partida->retomarPartida();
    } else if ((m_estado == Estado::Pausado || m_estado == Estado::ComoJogar) && novo == Estado::Jogando) {
        partida->retomarPartida();   // volta do pause ou do Como jogar
    } else if (m_estado == Estado::Jogando && (novo == Estado::Pausado || novo == Estado::ComoJogar)) {
        partida->pausarPartida();    // só pausa se estava rodando
    }

    // Marca de onde o jogador abriu o Como jogar, para ele saber para onde voltar
    if (novo == Estado::ComoJogar) {
        m_origemComoJogar = m_estado;
    }

    telaAtual().aoSair();            // a tela que está saindo se arruma

    // Sair de uma partida para a tela inicial abandona a partida: a próxima começa do zero
    const bool vindoDoJogo = (m_estado == Estado::Jogando || m_estado == Estado::Pausado ||
                              m_estado == Estado::Vitoria || m_estado == Estado::Derrota);
    if (novo == Estado::Inicial && vindoDoJogo) {
        partida->reiniciarPartida();
        m_telas.at(Estado::Jogando)->resetar();
    }

    m_estado = novo;
}

void GerenciadorDeTelas::continuarDoComoJogar() {
    if (m_estado != Estado::ComoJogar) return;

    // Veio da escolha de modo: o Enter começa o jogo. Nos outros casos, volta para onde estava.
    mudarEstado(m_origemComoJogar == Estado::Menu ? Estado::Jogando : m_origemComoJogar);
}

void GerenciadorDeTelas::voltarDoComoJogar() {
    if (m_estado != Estado::ComoJogar) return;
    mudarEstado(m_origemComoJogar);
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