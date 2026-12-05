#include "core/telas/GerenciadorDeTelas.h"
#include "core/interface.h"
#include "core/telas/TelaInicial.h"

TelaInicial::TelaInicial(GerenciadorDeTelas& gerenciador, Interface& interface)
    : Tela(gerenciador, interface),
        m_jogar{sf::FloatRect({300.f, 280.f}, {200.f, 56.f}), "Jogar"},
        m_comoJogar{sf::FloatRect({300.f, 350.f}, {200.f, 56.f}), "Como jogar"},
        m_sair{sf::FloatRect({300.f, 420.f}, {200.f, 56.f}), "Sair"} {}

void TelaInicial::desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) {
    m_interface.desenharCamadaEscura(janela, 150);

    m_interface.desenharTextoCentralizado(janela, "Tower Defense UFV", 56, {400.f, 170.f}, sf::Color(255, 225, 90), 3.f);
    m_interface.desenharTextoCentralizado(janela, "Defenda o campus!", 22, {400.f, 220.f}, sf::Color::White, 2.f);

    m_interface.desenharBotao(janela, m_jogar.area, m_jogar.texto, m_jogar.area.contains(mouse));
    m_interface.desenharBotao(janela, m_comoJogar.area, m_comoJogar.texto, m_comoJogar.area.contains(mouse));
    m_interface.desenharBotao(janela, m_sair.area, m_sair.texto, m_sair.area.contains(mouse));
}

void TelaInicial::tratarClique(sf::Vector2f pos) {
    if (m_jogar.area.contains(pos)) {
        m_gerenciador.mudarEstado(Estado::Jogando);
    } else if (m_comoJogar.area.contains(pos)) {
        m_gerenciador.mudarEstado(Estado::ComoJogar);
    } else if (m_sair.area.contains(pos)) {
        m_gerenciador.fechar();
    }
}

void TelaInicial::tratarTecla(sf::Keyboard::Key tecla) {
    if (tecla == sf::Keyboard::Key::Enter) {
        m_gerenciador.mudarEstado(Estado::Jogando);
    }
}