#include "core/telas/GerenciadorDeTelas.h"
#include "core/telas/TelaPause.h"
#include "core/interface.h"

TelaPause::TelaPause(GerenciadorDeTelas& gerenciador, Interface& interface)
    : Tela(gerenciador, interface),
        m_continuar{sf::FloatRect({280.f, 250.f}, {240.f, 56.f}), "Continuar"},
        m_reiniciar{sf::FloatRect({280.f, 320.f}, {240.f, 56.f}), "Reiniciar"},
        m_comoJogar{sf::FloatRect({280.f, 390.f}, {240.f, 56.f}), "Como jogar"},
        m_menu{sf::FloatRect({280.f, 460.f}, {240.f, 56.f}), "Tela inicial"} {}

void TelaPause::desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) {
    m_interface.desenharCamadaEscura(janela, 160);
    m_interface.desenharTextoCentralizado(janela, "Pausado", 52, {400.f, 180.f}, sf::Color(255, 225, 90), 3.f);
    m_interface.desenharBotao(janela, m_continuar.area, m_continuar.texto, m_continuar.area.contains(mouse));
    m_interface.desenharBotao(janela, m_reiniciar.area, m_reiniciar.texto, m_reiniciar.area.contains(mouse));
    m_interface.desenharBotao(janela, m_comoJogar.area, m_comoJogar.texto, m_comoJogar.area.contains(mouse));
    m_interface.desenharBotao(janela, m_menu.area, m_menu.texto, m_menu.area.contains(mouse));
}

void TelaPause::cancelarConfirmacao() {
    m_confirmando = false;
    m_reiniciar.texto = "Reiniciar";
}

void TelaPause::tratarClique(sf::Vector2f pos) {
    if (m_reiniciar.area.contains(pos)) {
        if (m_confirmando) {
            cancelarConfirmacao();
            m_gerenciador.reiniciarPartida();   // segundo clique: confirmou
        } else {
            m_confirmando = true;               // primeiro clique: pede confirmação
            m_reiniciar.texto = "Confirmar?";
        }
        return;
    }

    cancelarConfirmacao(); // clicar em qualquer outro lugar cancela

    if (m_continuar.area.contains(pos)) {
        m_gerenciador.mudarEstado(Estado::Jogando);
    } else if (m_comoJogar.area.contains(pos)) {
        m_gerenciador.mudarEstado(Estado::ComoJogar);
    } else if (m_menu.area.contains(pos)) {
        m_gerenciador.mudarEstado(Estado::Inicial);
    }
}

void TelaPause::tratarTecla(sf::Keyboard::Key tecla) {
    if (tecla == sf::Keyboard::Key::Escape || tecla == sf::Keyboard::Key::P || tecla == sf::Keyboard::Key::Space) {
        m_gerenciador.mudarEstado(Estado::Jogando);
    }
}