#include "core/telas/GerenciadorDeTelas.h"
#include "core/telas/TelaMenu.h"
#include "core/interface.h"
#include <iostream>

TelaMenu::TelaMenu(GerenciadorDeTelas& gerenciador, Interface& interface)
    : Tela(gerenciador, interface),
        m_interativo{sf::FloatRect({280.f, 280.f}, {240.f, 56.f}), "1 - Interativo"},
        m_headless{sf::FloatRect({280.f, 350.f}, {240.f, 56.f}), "2 - Headless"},
        m_enter{sf::FloatRect({280.f, 420.f}, {240.f, 56.f}), "Enter"} {}

void TelaMenu::desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) {
    m_interface.desenharCamadaEscura(janela, 150);

    m_interface.desenharTextoCentralizado(janela, "Escolha o modo", 56, {400.f, 170.f}, sf::Color(255, 225, 90), 3.f);
    m_interface.desenharTextoCentralizado(janela, "Como voce quer jogar?", 22, {400.f, 220.f}, sf::Color::White, 2.f);

    // O botão amarelo é o que o Enter vai confirmar
    m_interface.desenharBotao(janela, m_interativo.area, m_interativo.texto, m_destacado == 0);
    m_interface.desenharBotao(janela, m_headless.area, m_headless.texto, m_destacado == 1);
    m_interface.desenharBotao(janela, m_enter.area, m_enter.texto, m_enter.area.contains(mouse));

    // Aviso do modo headless (ainda não existe)
    if (m_avisoHeadless) {
        m_interface.desenharTextoCentralizado(janela, "Modo headless ainda nao disponivel.", 20,
                                              {400.f, 505.f}, sf::Color(255, 90, 90), 2.f);
    }
}

void TelaMenu::escolher(int modo) {
    m_destacado = modo;

    if (modo == 0) {
        m_avisoHeadless = false;
        m_gerenciador.mudarEstado(Estado::ComoJogar); // Interativo: vai para as instruções
    } else {
        m_avisoHeadless = true;                       // Headless: ainda não existe
        std::cout << "[modo] headless ainda nao implementado\n";
    }
}

void TelaMenu::tratarClique(sf::Vector2f pos) {
    if (m_interativo.area.contains(pos)) {
        escolher(0);
    } else if (m_headless.area.contains(pos)) {
        escolher(1);
    } else if (m_enter.area.contains(pos)) {
        escolher(m_destacado); // o Enter confirma o botão em destaque
    }
}

void TelaMenu::tratarTecla(sf::Keyboard::Key tecla) {
    using K = sf::Keyboard::Key;

    if (tecla == K::Num1 || tecla == K::Numpad1) {
        escolher(0);
    } else if (tecla == K::Num2 || tecla == K::Numpad2) {
        escolher(1);
    } else if (tecla == K::Enter) {
        escolher(m_destacado);
    } else if (tecla == K::Up) {
        m_destacado = 0;
    } else if (tecla == K::Down) {
        m_destacado = 1;
    } else if (tecla == K::Escape) {
        m_gerenciador.mudarEstado(Estado::Inicial);
    }
}

void TelaMenu::tratarMouseMovido(sf::Vector2f pos) {
    // O destaque segue o mouse quando ele passa por cima de um dos dois botões de modo
    if (m_interativo.area.contains(pos)) {
        m_destacado = 0;
    } else if (m_headless.area.contains(pos)) {
        m_destacado = 1;
    }
}