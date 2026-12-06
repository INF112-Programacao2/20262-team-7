#include "core/telas/GerenciadorDeTelas.h"
#include "core/telas/TelaVitoria.h"
#include "core/interface.h"
#include "ControlarPartida/Partida.h"
#include "ControlarPartida/Nucleo.h"
#include "ControlarPartida/GerenciadorDeOndas.h"

namespace {
    const sf::FloatRect PAINEL({212.f, 150.f}, {376.f, 320.f});
}

TelaVitoria::TelaVitoria(GerenciadorDeTelas& gerenciador, Interface& interface)
    : Tela(gerenciador, interface),
      m_reiniciar{sf::FloatRect({224.f, 380.f}, {168.f, 44.f}), "REINICIAR", "R"},
      m_sair{sf::FloatRect({408.f, 380.f}, {168.f, 44.f}), "SAIR", "S"} {}

void TelaVitoria::desenhar(sf::RenderWindow& janela, sf::Vector2f /*mouse*/) {
    ComponentesTela& ui = m_gerenciador.ui();

    m_interface.desenharCamadaEscura(janela, 150);
    ui.painel(janela, PAINEL);

    // Os 4 defensores comemorando
    ui.confetes(janela, sf::FloatRect({232.f, 190.f}, {336.f, 65.f}), 7, true);
    const char* defensores[4] = {"aluno.png", "Professor.png", "Monitor.png", "cozinheiro.png"};
    for (int i = 0; i < 4; i++) {
        ui.sprite(janela, defensores[i], {310.f + 60.f * i, 220.f}, 44.f);
    }

    ui.titulo(janela, "APROVADO!", 26, {400.f, 265.f});
    m_interface.desenharTextoCentralizado(janela, "Você defendeu a UFV!", 18,
                                          {400.f, 295.f}, sf::Color::White, 0.f);

    if (Partida* partida = m_gerenciador.getPartida()) {
        GerenciadorDeOndas& ondas = partida->getGerenciadorDeOndas();
        const Nucleo& nucleo = partida->getNucleo();
        ui.estatisticas(janela, ondas.getOndaAtual(), ondas.getTotalOndas(),
                        nucleo.getVidaAtual(), nucleo.getVidaMaxima(),
                        static_cast<int>(partida->getTempoDecorrido()));
    }

    ui.botaoTecla(janela, m_reiniciar.area, m_reiniciar.tecla, m_reiniciar.texto, m_destacado == 0);
    ui.botaoTecla(janela, m_sair.area, m_sair.tecla, m_sair.texto, m_destacado == 1);
}

void TelaVitoria::tratarClique(sf::Vector2f pos) {
    if (m_reiniciar.area.contains(pos)) {
        executar(0);
    } else if (m_sair.area.contains(pos)) {
        executar(1);
    }
}

void TelaVitoria::tratarMouseMovido(sf::Vector2f pos) {
    if (m_reiniciar.area.contains(pos)) m_destacado = 0;
    else if (m_sair.area.contains(pos)) m_destacado = 1;
}

void TelaVitoria::tratarTecla(sf::Keyboard::Key tecla) {
    using K = sf::Keyboard::Key;

    if (tecla == K::R) executar(0);
    else if (tecla == K::S) executar(1);
    else if (tecla == K::Left) m_destacado = 0;
    else if (tecla == K::Right) m_destacado = 1;
    else if (tecla == K::Enter) executar(m_destacado);
}

void TelaVitoria::executar(int indice) {
    if (indice == 0) {
        m_gerenciador.reiniciarPartida();
    } else {
        m_gerenciador.mudarEstado(Estado::Inicial);
    }
}