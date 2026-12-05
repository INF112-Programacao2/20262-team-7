#include "core/core.h"

Aplicacao::Aplicacao(bool mostrarPersonagens)
    : m_janela(sf::VideoMode({1200, 900}), "Tower Defense",
               sf::Style::Titlebar | sf::Style::Close),
      m_mostrarPersonagens(mostrarPersonagens),
      m_gerenciador(*this, m_interface)
{
    m_janela.setFramerateLimit(60);

    // Segurar tecla nao repete o evento
    m_janela.setKeyRepeatEnabled(false);

    // O jogo continua 800x600 (dimensoes do mapa), mas SFML escala pra janela maior
    m_janela.setView(sf::View(sf::FloatRect({0.f, 0.f}, {Mapa::LARGURA_JOGO, Mapa::ALTURA_JOGO})));
}

void Aplicacao::rodar()
{
    while (m_janela.isOpen())
    {
        float dt = m_relogio.restart().asSeconds();
        dt = std::min(dt, 0.1f);

        processarEventos();
        atualizar(dt);
        desenhar();
    }
}

void Aplicacao::processarEventos()
{
    while (const std::optional<sf::Event> evento = m_janela.pollEvent())
    {
        if (evento->is<sf::Event::Closed>())
        {
            m_janela.close();
        }
        else if (const auto* tecla = evento->getIf<sf::Event::KeyPressed>())
        {
            m_gerenciador.tratarTecla(tecla->code);
        }
        else if (const auto* clique = evento->getIf<sf::Event::MouseButtonPressed>())
        {
            // mapPixelToCoords corrige a escala da janela
            if (clique->button == sf::Mouse::Button::Left)
                m_gerenciador.tratarClique(m_janela.mapPixelToCoords(clique->position));
            else if (clique->button == sf::Mouse::Button::Right)
                m_gerenciador.tratarCliqueDireito();
        }
        else if (const auto* solto = evento->getIf<sf::Event::MouseButtonReleased>())
        {
            if (solto->button == sf::Mouse::Button::Left)
                m_gerenciador.tratarSoltar(m_janela.mapPixelToCoords(solto->position));
        }
        else if (const auto* mov = evento->getIf<sf::Event::MouseMoved>())
        {
            m_gerenciador.tratarMouseMovido(m_janela.mapPixelToCoords(mov->position));
        }
    }
}

void Aplicacao::atualizar(float dt)
{
    m_gerenciador.atualizar(dt);
}

void Aplicacao::desenhar()
{
    m_janela.clear(sf::Color(30, 30, 30));

    m_mapa.desenhar(m_janela);

    // Desenha os personagens parados por cima do mapa (teste 2)
    if (m_mostrarPersonagens)
    {
        m_interface.desenhar(m_janela);
    }

    const sf::Vector2f mouse = m_janela.mapPixelToCoords(sf::Mouse::getPosition(m_janela));
    m_gerenciador.desenhar(m_janela, mouse);

    m_janela.display();
}