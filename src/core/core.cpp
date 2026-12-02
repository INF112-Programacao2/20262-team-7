#include "core/core.h"
#include "ControlarPartida/Partida.h"
#include "Tabuleiro.h"
#include <cmath>

Aplicacao::Aplicacao(bool mostrarPersonagens)
    : m_janela(sf::VideoMode({1200, 900}), "Tower Defense",
               sf::Style::Titlebar | sf::Style::Close),
      m_mostrarPersonagens(mostrarPersonagens) {
    m_janela.setFramerateLimit(60);

    // Segurar tecla nao repete o evento
    m_janela.setKeyRepeatEnabled(false); 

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
        else if (const auto* tecla = evento->getIf<sf::Event::KeyPressed>()) {
            if (tecla->code == sf::Keyboard::Key::Space && m_partida) {
                alternarPartida();
            }
        }   else if (const auto* clique = evento->getIf<sf::Event::MouseButtonPressed>()) {
            if (clique->button == sf::Mouse::Button::Left) {
                // mapPixelToCoords corrige a escala
                tratarClique(m_janela.mapPixelToCoords(clique->position));
            }
        }
    }
}

void Aplicacao::alternarPartida() {
    if (m_partida->estaEmAndamento()) {
        m_partida->pausarPartida();
    } else {
        // Nao iniciada -> iniciar(); pausada -> retomar().
        m_partida->iniciarPartida();
        m_partida->retomarPartida();
    }
}

void Aplicacao::atualizar(float dt) {
    if (!m_partida) return;

    m_acumulador += dt;
    while (m_acumulador >= PASSO_DE_TEMPO) {
        m_partida->executarCiclo();
        m_acumulador -= PASSO_DE_TEMPO;
    }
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

    if (m_partida) {
        m_interface.desenharTabuleiro(m_janela, m_partida->getTabuleiro());
        m_interface.desenharHUD(m_janela, *m_partida);  
    }

    m_janela.display();
}

void Aplicacao::tratarClique(sf::Vector2f pos) {
    int linha  = static_cast<int>(std::floor(pos.y / Mapa::TAMANHO_TILE)) - Mapa::LINHAS_HUD;
    int coluna = static_cast<int>(std::floor(pos.x / Mapa::TAMANHO_TILE)) - Mapa::COLUNA_INICIO_JOGO;
    std::cout << "[clique] (" << pos.x << ", " << pos.y << ") -> celula ("
              << linha << ", " << coluna << ")\n";
}