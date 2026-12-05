#include "core/telas/GerenciadorDeTelas.h"
#include "core/telas/TelaVitoria.h"
#include "core/interface.h"

TelaVitoria::TelaVitoria(GerenciadorDeTelas& gerenciador, Interface& interface)
    : Tela(gerenciador, interface),
        m_jogarDeNovo{sf::FloatRect({280.f, 290}, {240.f, 56.f}), "Jogar de novo"},
        m_menu{sf::FloatRect({280.f, 360}, {240.f, 56.f}), "Menu principal"} {}

void TelaVitoria::desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) {
    m_interface.desenharCamadaEscura(janela, 170);
    m_interface.desenharTextoCentralizado(janela, "Vitória!", 56, {400.f, 190.f}, sf::Color(120, 255, 120), 3.f);
    m_interface.desenharBotao(janela, m_jogarDeNovo.area, m_jogarDeNovo.texto, m_jogarDeNovo.area.contains(mouse));
    m_interface.desenharBotao(janela, m_menu.area, m_menu.texto, m_menu.area.contains(mouse));
}

void TelaVitoria::tratarClique(sf::Vector2f pos) {
    if(m_jogarDeNovo.area.contains(pos)){
        
    } else if(m_menu.area.contains(pos)){
        m_gerenciador.mudarEstado(Estado::Menu);
    }
}