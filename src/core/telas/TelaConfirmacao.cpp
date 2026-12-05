#include "core/telas/GerenciadorDeTelas.h"
#include "core/telas/TelaConfirmacao.h"
#include "core/interface.h"

TelaConfirmacao::TelaConfirmacao(GerenciadorDeTelas& gerenciador, Interface& interface)
    : Tela(gerenciador, interface),
        m_sim{sf::FloatRect({240.f, 300.f}, {150.f, 56.f}), "Sim"},
        m_nao{sf::FloatRect({410.f, 300.f}, {150.f, 56.f}), "Nao"} {}

void TelaConfirmacao::desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) {
    // O título e o aviso mudam conforme o botão que foi apertado
    const bool reiniciar = (m_gerenciador.getAcaoPendente() == AcaoConfirmacao::Reiniciar);

    m_interface.desenharCamadaEscura(janela, 170);
    m_interface.desenharTextoCentralizado(janela, reiniciar ? "Reiniciar?" : "Sair?", 52,
                                          {400.f, 190.f}, sf::Color(255, 225, 90), 3.f);
    m_interface.desenharTextoCentralizado(janela,
                                          reiniciar ? "A partida recomeca do zero."
                                                    : "Voce volta para a tela inicial e perde a partida.",
                                          22, {400.f, 250.f}, sf::Color::White, 2.f);

    m_interface.desenharBotao(janela, m_sim.area, m_sim.texto, m_sim.area.contains(mouse));
    m_interface.desenharBotao(janela, m_nao.area, m_nao.texto, m_nao.area.contains(mouse));
}

void TelaConfirmacao::tratarClique(sf::Vector2f pos) {
    if (m_sim.area.contains(pos)) {
        m_gerenciador.confirmar();   // Sim: reinicia ou sai
    } else if (m_nao.area.contains(pos)) {
        m_gerenciador.cancelar();    // Não: volta para onde estava
    }
}

void TelaConfirmacao::tratarTecla(sf::Keyboard::Key tecla) {
    if (tecla == sf::Keyboard::Key::Enter) {
        m_gerenciador.confirmar();
    } else if (tecla == sf::Keyboard::Key::Escape || tecla == sf::Keyboard::Key::N) {
        m_gerenciador.cancelar();
    }
}