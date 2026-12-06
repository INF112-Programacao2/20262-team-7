#include "core/telas/GerenciadorDeTelas.h"
#include "core/telas/TelaConfirmacao.h"
#include "core/interface.h"

namespace {
    const sf::FloatRect PAINEL({212.f, 150.f}, {376.f, 320.f});
}

TelaConfirmacao::TelaConfirmacao(GerenciadorDeTelas& gerenciador, Interface& interface)
    : Tela(gerenciador, interface),
      m_sim{sf::FloatRect({248.f, 367.f}, {144.f, 44.f}), "SIM", "S"},
      m_nao{sf::FloatRect({408.f, 367.f}, {144.f, 44.f}), "NÃO", "N"} {}

void TelaConfirmacao::desenhar(sf::RenderWindow& janela, sf::Vector2f /*mouse*/) {
    ComponentesTela& ui = m_gerenciador.ui();
    const bool reiniciar = (m_gerenciador.getAcaoPendente() == AcaoConfirmacao::Reiniciar);

    m_interface.desenharCamadaEscura(janela, 150); 
    ui.painel(janela, PAINEL);
    ui.iconeAviso(janela, {400.f, 230.f});
    ui.titulo(janela, reiniciar ? "REINICIAR?" : "SAIR DO JOGO?", 22, {400.f, 281.f});

    // Texto comum continua na Interface, que já faz isso
    m_interface.desenharTextoCentralizado(janela,
        reiniciar ? "A partida atual será perdida" : "O progresso desta partida",
        18, {400.f, 317.f}, sf::Color::White, 0.f);
    m_interface.desenharTextoCentralizado(janela,
        reiniciar ? "e você recomeça do zero." : "será perdido.",
        18, {400.f, 337.f}, sf::Color::White, 0.f);

    ui.botaoTecla(janela, m_sim.area, m_sim.tecla, m_sim.texto, m_destacado == 0);
    ui.botaoTecla(janela, m_nao.area, m_nao.tecla, m_nao.texto, m_destacado == 1);
}

void TelaConfirmacao::tratarClique(sf::Vector2f pos) {
    if (m_sim.area.contains(pos)) {
        m_gerenciador.confirmar();   // Sim: reinicia ou sai
    } else if (m_nao.area.contains(pos)) {
        m_gerenciador.cancelar();    // Não: volta para onde estava
    }
}

void TelaConfirmacao::tratarMouseMovido(sf::Vector2f pos) {
    if (m_sim.area.contains(pos)) m_destacado = 0;
    else if (m_nao.area.contains(pos)) m_destacado = 1;
}

void TelaConfirmacao::tratarTecla(sf::Keyboard::Key tecla) {
    using K = sf::Keyboard::Key;

    if (tecla == K::S) {
        m_gerenciador.confirmar();
    } else if (tecla == K::N || tecla == K::Escape) {
        m_gerenciador.cancelar();
    } else if (tecla == K::Left) {
        m_destacado = 0;
    } else if (tecla == K::Right) {
        m_destacado = 1;
    } else if (tecla == K::Enter) {
        if (m_destacado == 0) m_gerenciador.confirmar();
        else m_gerenciador.cancelar();
    }
}