#include "core/telas/GerenciadorDeTelas.h"
#include "core/telas/TelaDerrota.h"
#include "core/interface.h"
#include "ControlarPartida/Partida.h"
#include "ControlarPartida/GerenciadorDeOndas.h"
#include <string>

TelaDerrota::TelaDerrota(GerenciadorDeTelas& gerenciador, Interface& interface)
    : Tela(gerenciador, interface),
        m_jogarDeNovo{sf::FloatRect({280.f, 290}, {240.f, 56.f}), "Jogar de novo"},
        m_menu{sf::FloatRect({280.f, 360}, {240.f, 56.f}), "Menu principal"} {}

void TelaDerrota::desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) {
    m_interface.desenharCamadaEscura(janela, 170);
    m_interface.desenharTextoCentralizado(janela, "Reprovado!", 56,
                                          {400.f, 190.f}, sf::Color(255, 90, 90), 3.f);

    // Até que onda o jogador chegou (a informação já existe no GerenciadorDeOndas)
    if (Partida* partida = m_gerenciador.getPartida()) {
        GerenciadorDeOndas& ondas = partida->getGerenciadorDeOndas();
        const std::string texto = "Você chegou à onda " + std::to_string(ondas.getOndaAtual()) +
                                  " de " + std::to_string(ondas.getTotalOndas());
        m_interface.desenharTextoCentralizado(janela, texto, 24,
                                              {400.f, 250.f}, sf::Color::White, 2.f);
    }

    m_interface.desenharBotao(janela, m_jogarDeNovo.area, m_jogarDeNovo.texto, m_jogarDeNovo.area.contains(mouse));
    m_interface.desenharBotao(janela, m_menu.area,        m_menu.texto,        m_menu.area.contains(mouse));
}

void TelaDerrota::tratarClique(sf::Vector2f pos) {
    if(m_jogarDeNovo.area.contains(pos)){
        m_gerenciador.reiniciarPartida();
    } else if(m_menu.area.contains(pos)){
        m_gerenciador.mudarEstado(Estado::Inicial);
    }
}