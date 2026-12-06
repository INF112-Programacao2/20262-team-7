#include "core/telas/GerenciadorDeTelas.h"
#include "core/telas/TelaDerrota.h"
#include "core/interface.h"
#include "ControlarPartida/Partida.h"
#include "ControlarPartida/Nucleo.h"
#include "ControlarPartida/GerenciadorDeOndas.h"

namespace {
    const sf::FloatRect PAINEL({212.f, 150.f}, {376.f, 320.f});
}

TelaDerrota::TelaDerrota(GerenciadorDeTelas& gerenciador, Interface& interface)
    : Tela(gerenciador, interface),
      m_reiniciar{sf::FloatRect({224.f, 380.f}, {168.f, 44.f}), "REINICIAR", "R"},
      m_sair{sf::FloatRect({408.f, 380.f}, {168.f, 44.f}), "SAIR", "S"} {}

void TelaDerrota::desenhar(sf::RenderWindow& janela, sf::Vector2f /*mouse*/) {
    ComponentesTela& ui = m_gerenciador.ui();

    m_interface.desenharCamadaEscura(janela, 150);
    ui.painel(janela, PAINEL);

    // Os inimigos comemorando (o chefe é maior e fica no meio)
    ui.confetes(janela, sf::FloatRect({232.f, 190.f}, {336.f, 65.f}), 3, false);
    ui.sprite(janela, "prova_surpresa.png", {319.f, 217.f}, 40.f);
    ui.sprite(janela, "reprovacao.png", {399.f, 208.f}, 64.f);
    ui.sprite(janela, "prazo_de_entrega.png", {481.f, 217.f}, 40.f);

    ui.titulo(janela, "REPROVADO!", 22, {400.f, 265.f}, sf::Color(255, 90, 90));
    m_interface.desenharTextoCentralizado(janela, "Os inimigos chegaram ao núcleo.", 18,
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

void TelaDerrota::tratarClique(sf::Vector2f pos) {
    if (m_reiniciar.area.contains(pos)) {
        executar(0);
    } else if (m_sair.area.contains(pos)) {
        executar(1);
    }
}

void TelaDerrota::tratarMouseMovido(sf::Vector2f pos) {
    if (m_reiniciar.area.contains(pos)) m_destacado = 0;
    else if (m_sair.area.contains(pos)) m_destacado = 1;
}

void TelaDerrota::tratarTecla(sf::Keyboard::Key tecla) {
    using K = sf::Keyboard::Key;

    if (tecla == K::R) executar(0);
    else if (tecla == K::S) executar(1);
    else if (tecla == K::Left) m_destacado = 0;
    else if (tecla == K::Right) m_destacado = 1;
    else if (tecla == K::Enter) executar(m_destacado);
}

void TelaDerrota::executar(int indice) {
    if (indice == 0) {
        m_gerenciador.reiniciarPartida();
    } else {
        m_gerenciador.mudarEstado(Estado::Inicial);
    }
}