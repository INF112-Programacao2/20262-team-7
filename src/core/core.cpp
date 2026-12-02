#include "core/core.h"
#include "ControlarPartida/Partida.h"
#include "Tabuleiro.h"
#include "Defensor.h"
#include "FabricaDeEntidades.h"
#include "ControlarPartida/Economia.h"

#include <cmath>

Aplicacao::Aplicacao(bool mostrarPersonagens)
    : m_janela(sf::VideoMode({1200, 900}), "Tower Defense",
               sf::Style::Titlebar | sf::Style::Close),
      m_mostrarPersonagens(mostrarPersonagens)
{
    m_janela.setFramerateLimit(60);

    // Segurar tecla nao repete o evento
    m_janela.setKeyRepeatEnabled(false);

    // O jogo continua 800x600 (dimensoes do mapa), mas SFML escala pra janela maior
    m_janela.setView(sf::View(sf::FloatRect({0.f, 0.f}, {800.f, 600.f})));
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
        else if (const auto *tecla = evento->getIf<sf::Event::KeyPressed>())
        {
            tratarTecla(tecla->code);
        }
                else if (const auto* clique = evento->getIf<sf::Event::MouseButtonPressed>()) {
            if (clique->button == sf::Mouse::Button::Left) {
                // mapPixelToCoords corrige a escala
                tratarClique(m_janela.mapPixelToCoords(clique->position));
            } else if (clique->button == sf::Mouse::Button::Right &&
                       m_estado == Estado::Jogando) {
                m_selecionado.clear(); // solta o card selecionado
            }
        }
    }
}

void Aplicacao::tratarTecla(sf::Keyboard::Key tecla)
{
    switch (m_estado)
    {
    case Estado::Menu:
    // Atalho de teclado (o botão "Jogar" faz a mesma coisa)
    if (tecla == sf::Keyboard::Key::Enter) mudarEstado(Estado::Jogando); break;

    case Estado::Jogando:
        if (tecla ==
            sf::Keyboard::Key::Escape ||
                tecla == sf::Keyboard::Key::P ||
                tecla == sf::Keyboard::Key::Space) {
                mudarEstado(Estado::Pausado);
        } else {
                selecionarPorTecla(tecla);
        }
        break;

     case Estado::Pausado:
        if (tecla == sf::Keyboard::Key::Escape ||
                tecla == sf::Keyboard::Key::P ||
                tecla == sf::Keyboard::Key::Space) {
                mudarEstado(Estado::Jogando);
        }
        break;
    case Estado::Vitoria:
    case Estado::Derrota:
        break; // etapa 4
    }
}

void Aplicacao::mudarEstado(Estado novo)
{
    if (!m_partida)
        return;

    if (m_estado == Estado::Menu && novo == Estado::Jogando) {
        m_partida->iniciarPartida();
        m_partida->retomarPartida();   // garante que sai do pause se veio de "Menu principal"
    }
    else if (m_estado == Estado::Pausado && novo == Estado::Jogando)
    {
        m_partida->retomarPartida(); // volta do pause
    }
    else if (novo == Estado::Pausado)
    {
        m_partida->pausarPartida(); // congela a partida
    }

    m_estado = novo;
}

void Aplicacao::atualizar(float dt)
{
    if (m_estado != Estado::Jogando || !m_partida)
        return;

    m_acumulador += dt;
    while (m_acumulador >= PASSO_DE_TEMPO)
    {
        m_partida->executarCiclo();
        m_acumulador -= PASSO_DE_TEMPO;
    }
}

void Aplicacao::desenhar()
{
    // Desenha o fundo da janela com uma cor
    m_janela.clear(sf::Color(30, 30, 30));

    // Desenha o mapa na tela
    m_mapa.desenhar(m_janela); // Desenha a grelha na tela

    // Desenha os personagens parados por cima do mapa (teste 2)
    if (m_mostrarPersonagens)
    {
        m_interface.desenhar(m_janela);
    }

    // No menu só aparece o mapa. Nos outros estados o jogo é desenhado
    // (no pause ele fica congelado, e nas próximas etapas vamos pôr telas por cima).
    if (m_partida && m_estado != Estado::Menu)
    {
        m_interface.desenharTabuleiro(m_janela, m_partida->getTabuleiro());
        m_interface.desenharHUD(m_janela, *m_partida);
        m_interface.desenharCardsHUD(m_janela,
                                     m_partida->getFase().getDefensoresDisponiveis(),
                                     m_selecionado,
                                     m_partida->getEconomia().getSaldo());
    }

    if (m_estado == Estado::Menu) {
        sf::Vector2f mouse = m_janela.mapPixelToCoords(sf::Mouse::getPosition(m_janela));
        m_interface.desenharMenu(m_janela, mouse);
    }

    if (m_estado == Estado::Pausado) {
        sf::Vector2f mouse = m_janela.mapPixelToCoords(sf::Mouse::getPosition(m_janela));
        m_interface.desenharPause(m_janela, mouse);
    }

    m_janela.display();
}

void Aplicacao::tratarClique(sf::Vector2f pos) {
    if (m_estado == Estado::Menu) {
        if (m_interface.cliqueJogar(pos)) {
            mudarEstado(Estado::Jogando);
        } else if (m_interface.cliqueSair(pos)) {
            m_janela.close();
        }
        return;
    }

    if (m_estado == Estado::Pausado) {
        if (m_interface.cliqueContinuar(pos)) {
            mudarEstado(Estado::Jogando);
        } else if (m_interface.cliqueReiniciar(pos)) {
            // TODO etapa 5: criar uma Partida nova
        } else if (m_interface.cliqueMenuPrincipal(pos)) {
            m_selecionado.clear();
            mudarEstado(Estado::Menu);
        }
        return;
    }

    if (m_estado != Estado::Jogando || !m_partida) return;

    const auto &disponiveis = m_partida->getFase().getDefensoresDisponiveis();

    if (m_interface.selecionarCardHUD(pos, disponiveis, m_selecionado))
    {
        return;
    }

    int linha = static_cast<int>(std::floor(pos.y / Mapa::TAMANHO_TILE)) - Mapa::LINHAS_HUD;
    int coluna = static_cast<int>(std::floor(pos.x / Mapa::TAMANHO_TILE)) - Mapa::COLUNA_INICIO_JOGO;

    std::cout << "[clique] pos=(" << pos.x << ", " << pos.y << ") -> ("
              << linha << ", " << coluna << ") sel='" << m_selecionado << "'\n";

    if (m_selecionado.empty())
        return;

    Tabuleiro &tabuleiro = m_partida->getTabuleiro();
    if (!tabuleiro.posicao_valida(linha, coluna))
        return;
    if (tabuleiro.get_defensor(linha, coluna))
    {
        std::cout << "[aviso] celula ocupada\n";
        return;
    }

    Economia &economia = m_partida->getEconomia();
    Defensor *novo = nullptr;
    bool posicionado = false; // true = o Tabuleiro passou a ser o dono do defensor
    try
    {
        novo = FabricaDeEntidades::criar_defensor(m_selecionado);
        const int custo = novo->get_custo();

        if (economia.getSaldo() < custo)
        {
            delete novo;
            std::cout << "[aviso] saldo insuficiente (" << economia.getSaldo()
                      << " < " << custo << ")\n";
            return;
        }

        tabuleiro.validar_e_posicionar(novo, linha, coluna);
        posicionado = true;
        economia.removerSaldo(custo);
    }
    catch (const std::exception &e)
    {
        if (novo && !posicionado)
            delete novo;
        std::cout << "[aviso] " << e.what() << "\n";
    }
}

void Aplicacao::selecionarPorTecla(sf::Keyboard::Key tecla)
{
    if (!m_partida)
        return;

    int i = static_cast<int>(tecla) - static_cast<int>(sf::Keyboard::Key::Num1);
    const auto &disponiveis = m_partida->getFase().getDefensoresDisponiveis();

    int total_slots = std::min(4, static_cast<int>(disponiveis.size()));
    if (i >= 0 && i < total_slots)
    {
        m_selecionado = disponiveis[i];
        std::cout << "[selecionado] " << m_selecionado << "\n";
    }
}