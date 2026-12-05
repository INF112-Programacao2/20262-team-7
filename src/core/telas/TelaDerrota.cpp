#include "core/telas/GerenciadorDeTelas.h"
#include "core/telas/TelaDerrota.h"
#include "core/interface.h"

TelaDerrota::TelaDerrota(GerenciadorDeTelas& gerenciador, Interface& interface)
    : Tela(gerenciador, interface),
        m_jogarDeNovo{sf::FloatRect({280.f, 290}, {240.f, 56.f}), "Jogar de novo"},
        m_menu{sf::FloatRect({280.f, 360}, {240.f, 56.f}), "Menu principal"} {}

void TelaDerrota::desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) {
    m_interface.desenharCamadaEscura(janela, 170);
    m_interface.desenharTextoCentralizado(janela, "Reprovado!", 56, {400.f, 190.f}, sf::Color(255, 90, 90), 3.f);
    m_interface.desenharBotao(janela, m_jogarDeNovo.area, m_jogarDeNovo.texto, m_jogarDeNovo.area.contains(mouse));
    m_interface.desenharBotao(janela, m_menu.area, m_menu.texto, m_menu.area.contains(mouse));
}

void TelaDerrota::tratarClique(sf::Vector2f pos) {
    if(m_jogarDeNovo.area.contains(pos)){
        
    } else if(m_menu.area.contains(pos)){
        m_gerenciador.mudarEstado(Estado::Menu);
    }
}