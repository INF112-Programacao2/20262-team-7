#include "core/telas/GerenciadorDeTelas.h"
#include "core/telas/TelaVitoria.h"
#include "core/interface.h"
#include "ControlarPartida/Partida.h"
#include <string>

TelaVitoria::TelaVitoria(GerenciadorDeTelas &gerenciador, Interface &interface)
    : Tela(gerenciador, interface),
      m_jogarDeNovo{sf::FloatRect({280.f, 290}, {240.f, 56.f}), "Jogar de novo"},
      m_menu{sf::FloatRect({280.f, 360}, {240.f, 56.f}), "Menu principal"} {}

void TelaVitoria::desenhar(sf::RenderWindow &janela, sf::Vector2f mouse)
{
    m_interface.desenharCamadaEscura(janela, 170);
    m_interface.desenharTextoCentralizado(janela, "Voce passou!", 56,
                                          {400.f, 190.f}, sf::Color(120, 255, 120), 3.f);

    // Tempo que a partida durou (a Partida já guarda isso)
    if (Partida *partida = m_gerenciador.getPartida())
    {
        const int total = static_cast<int>(partida->getTempoDecorrido());
        const int min = total / 60;
        const int seg = total % 60;
        const std::string tempo = "Tempo: " + std::to_string(min) + ":" +
                                  (seg < 10 ? "0" : "") + std::to_string(seg);
        m_interface.desenharTextoCentralizado(janela, tempo, 24,
                                              {400.f, 250.f}, sf::Color::White, 2.f);
    }

    m_interface.desenharBotao(janela, m_jogarDeNovo.area, m_jogarDeNovo.texto, m_jogarDeNovo.area.contains(mouse));
    m_interface.desenharBotao(janela, m_menu.area, m_menu.texto, m_menu.area.contains(mouse));
}

void TelaVitoria::tratarClique(sf::Vector2f pos)
{
    if (m_jogarDeNovo.area.contains(pos))
    {
        m_gerenciador.reiniciarPartida();
    }
    else if (m_menu.area.contains(pos))
    {
        m_gerenciador.mudarEstado(Estado::Inicial);
    }
}