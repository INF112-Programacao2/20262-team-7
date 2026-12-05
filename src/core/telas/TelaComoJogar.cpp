#include "core/telas/GerenciadorDeTelas.h"
#include "core/telas/TelaComoJogar.h"
#include "core/interface.h"
#include <string>
#include <vector>

namespace {
    // Uma linha da tela: o texto e se é um título de seção
    struct Linha {
        std::string texto;
        bool titulo;
    };

    // Para mudar as instruções, é só editar esta lista
    const std::vector<Linha> LINHAS = {
        {"OBJETIVO", true},
        {"Proteja o nucleo: se a vida dele chegar a 0, voce perde.", false},
        {"Sobreviva a todas as ondas de inimigos para vencer.", false},
        {"DEFENSORES", true},
        {"Escolha um card com o mouse ou com as teclas 1 a 4.", false},
        {"Arraste o card ate o tabuleiro ou clique numa celula livre.", false},
        {"Cada defensor custa fichas do RU.", false},
        {"Botao direito do mouse: solta o card escolhido.", false},
        {"ATALHOS", true},
        {"P, Espaco ou Esc: pausar o jogo.", false},
    };
}

TelaComoJogar::TelaComoJogar(GerenciadorDeTelas& gerenciador, Interface& interface)
    : Tela(gerenciador, interface),
        m_continuar{sf::FloatRect({300.f, 510.f}, {200.f, 56.f}), "Enter"} {}

bool TelaComoJogar::desenhaJogoAoFundo() const {
    const Estado origem = m_gerenciador.getOrigemComoJogar();
    return origem == Estado::Jogando || origem == Estado::Pausado;
}

void TelaComoJogar::desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) {
    m_interface.desenharCamadaEscura(janela, 190);
    m_interface.desenharTextoCentralizado(janela, "Como jogar", 48, {400.f, 60.f}, sf::Color(255, 225, 90), 3.f);

    float y = 125.f;
    for (const Linha& linha : LINHAS) {
        if (linha.titulo) {
            m_interface.desenharTextoCentralizado(janela, linha.texto, 24, {400.f, y}, sf::Color(255, 225, 90), 2.f);
        } else {
            m_interface.desenharTextoCentralizado(janela, linha.texto, 20, {400.f, y}, sf::Color::White, 2.f);
        }
        y += 34.f;
    }

    m_interface.desenharBotao(janela, m_continuar.area, m_continuar.texto, m_continuar.area.contains(mouse));
}

void TelaComoJogar::tratarClique(sf::Vector2f pos) {
    if (m_continuar.area.contains(pos)) {
        m_gerenciador.continuarDoComoJogar();
    }
}

void TelaComoJogar::tratarTecla(sf::Keyboard::Key tecla) {
    if (tecla == sf::Keyboard::Key::Enter) {
        m_gerenciador.continuarDoComoJogar();   // Enter: começa o jogo ou volta ao estado dele
    } else if (tecla == sf::Keyboard::Key::Escape ||
               tecla == sf::Keyboard::Key::Backspace ||
               tecla == sf::Keyboard::Key::H) {
        m_gerenciador.voltarDoComoJogar();      // volta para a tela de onde veio
    }
}