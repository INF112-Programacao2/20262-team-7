#include "core/telas/GerenciadorDeTelas.h"
#include "core/core.h"
#include "ControlarPartida/Partida.h"

GerenciadorDeTelas::GerenciadorDeTelas(Aplicacao& app, Interface& interface) : m_app(app) {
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
void GerenciadorDeTelas::mudarEstado(Estado novo){
    Partida* partida = getPartida();
    if (!partida) return;

    if(m_estado == Estado::Menu && novo == Estado::Jogando){
        partida->iniciarPartida();
        partida->retomarPartida();
    } else if(m_estado == Estado::Pausado && novo == Estado::Jogando){
        partida->retomarPartida();
    } else if(novo==Estado::Pausado){
        partida->pausarPartida();
    }

    telaAtual().aoSair();
    if(novo==Estado::Menu){
        m_telas.at(Estado::Jogando)->resetar();
    }

    m_estado=novo;
}

// Retorna a partida atual, se houver, ou nullptr caso contrário
Partida* GerenciadorDeTelas::getPartida() const {return m_app.getPartida();}
void GerenciadorDeTelas::fechar() { m_app.fechar(); }