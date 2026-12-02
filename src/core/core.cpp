#include "core/core.h"

Aplicacao::Aplicacao(bool mostrarPersonagens)
    : m_janela(sf::VideoMode({1200, 900}), "Tower Defense",
               sf::Style::Titlebar | sf::Style::Close),
      m_mostrarPersonagens(mostrarPersonagens) {
    m_janela.setFramerateLimit(60);

    // O jogo continua 800x600 (dimensoes do mapa), mas SFML escala pra janela maior
    m_janela.setView(sf::View(sf::FloatRect({0.f, 0.f}, {800.f, 600.f})));
}

void Aplicacao::rodar() {
    while (m_janela.isOpen()) {
        float dt = m_relogio.restart().asSeconds();
        dt = std::min(dt, 0.1f);

        processarEventos();
        atualizar(dt);
        desenhar();
    }
}

void Aplicacao::processarEventos() {
    while (const std::optional<sf::Event> evento = m_janela.pollEvent()) {
        if (evento->is<sf::Event::Closed>()) {
            m_janela.close();
        }
    }
}

void Aplicacao::atualizar(float dt) {
    //std::cout << "dt: " << dt << " s" << std::endl;
}

void Aplicacao::desenhar() {
    // Desenha o fundo da janela com uma cor 
    m_janela.clear(sf::Color(30, 30, 30));

    // Desenha o mapa na tela
    m_mapa.desenhar(m_janela); // Desenha a grelha na tela

    // Desenha os personagens parados por cima do mapa (teste 2)
    if (m_mostrarPersonagens) {
        m_interface.desenhar(m_janela);
    }

    if (m_tabuleiro) {
        m_interface.desenharTabuleiro(m_janela, *m_tabuleiro);
    }

    m_janela.display();
}