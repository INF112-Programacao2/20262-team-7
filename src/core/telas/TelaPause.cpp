#include "core/telas/GerenciadorDeTelas.h"
#include "core/telas/TelaPause.h"
#include "core/interface.h"

namespace {
    const sf::FloatRect PAINEL({212.f, 150.f}, {376.f, 320.f});

    // Botões empilhados: 300 x 44, de 54 em 54 pixels
    sf::FloatRect areaDoBotao(int i) {
        return sf::FloatRect({250.f, 229.f + 54.f * i}, {300.f, 44.f});
    }
}

TelaPause::TelaPause(GerenciadorDeTelas& gerenciador, Interface& interface)
    : Tela(gerenciador, interface),
      m_botoes{Botao{areaDoBotao(0), "CONTINUAR", "P"},
               Botao{areaDoBotao(1), "REINICIAR", "R"},
               Botao{areaDoBotao(2), "COMO JOGAR", "H"},
               Botao{areaDoBotao(3), "SAIR", "S"}} {}

void TelaPause::desenhar(sf::RenderWindow& janela, sf::Vector2f /*mouse*/) {
    ComponentesTela& ui = m_gerenciador.ui();

    m_interface.desenharCamadaEscura(janela, 150); 
    ui.painel(janela, PAINEL);
    ui.titulo(janela, "JOGO PAUSADO", 22, {400.f, 193.f});

    for (int i = 0; i < QTD; i++) {
        ui.botaoTecla(janela, m_botoes[i].area, m_botoes[i].tecla,
                      m_botoes[i].texto, i == m_destacado);
    }
}

void TelaPause::tratarClique(sf::Vector2f pos) {
    for (int i = 0; i < QTD; i++) {
        if (m_botoes[i].area.contains(pos)) {
            executar(i);
            return;
        }
    }
}

void TelaPause::tratarMouseMovido(sf::Vector2f pos) {
    for (int i = 0; i < QTD; i++) {
        if (m_botoes[i].area.contains(pos)) m_destacado = i;
    }
}

void TelaPause::tratarTecla(sf::Keyboard::Key tecla) {
    using K = sf::Keyboard::Key;

    if (tecla == K::Escape || tecla == K::P || tecla == K::Space) executar(0);
    else if (tecla == K::R) executar(1);
    else if (tecla == K::H) executar(2);
    else if (tecla == K::S) executar(3);
    else if (tecla == K::Up)   m_destacado = (m_destacado + QTD - 1) % QTD;
    else if (tecla == K::Down) m_destacado = (m_destacado + 1) % QTD;
    else if (tecla == K::Enter) executar(m_destacado);
}

void TelaPause::executar(int indice) {
    switch (indice) {
    case 0: m_gerenciador.mudarEstado(Estado::Jogando); break;
    case 1: m_gerenciador.pedirConfirmacao(AcaoConfirmacao::Reiniciar); break;
    case 2: m_gerenciador.mudarEstado(Estado::ComoJogar); break;
    case 3: m_gerenciador.pedirConfirmacao(AcaoConfirmacao::Sair); break;
    }
}