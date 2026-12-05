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
            } else if (clique->button == sf::Mouse::Button::Right && m_estado == Estado::Jogando) {
                m_selecionado.clear(); // solta o card selecionado
                m_arrastando = false;
            }
        }
        else if (const auto* solto = evento->getIf<sf::Event::MouseButtonReleased>()) {
            if (solto->button == sf::Mouse::Button::Left) {
                soltarArrasto(m_janela.mapPixelToCoords(solto->position));
            }
        }
        else if (const auto* mov = evento->getIf<sf::Event::MouseMoved>()) {
            m_posMouse = m_janela.mapPixelToCoords(mov->position);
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

    m_arrastando = false; // solta o card se estava arrastando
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
        m_interface.desenharCardsHUD(m_janela, m_partida->getFase().getDefensoresDisponiveis(), m_selecionado, m_partida->getEconomia().getSaldo());
        
        // Card sendo arrastado: defensor preso ao mouse + célula de destino
        if (m_arrastando && m_estado == Estado::Jogando)
        {
            int linha = 0, coluna = 0;
            const bool temCelula = celulaEm(m_posMouse, linha, coluna);
            m_interface.desenharArrasto(m_janela, m_selecionado, m_posMouse, temCelula, linha, coluna, temCelula && podePosicionar(linha, coluna));
        }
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

        const auto &disponiveis = m_partida->getFase().getDefensoresDisponiveis();

    // Apertou num card: seleciona e já começa a arrastar (se soltar em cima do próprio card,
    // vira um clique normal e o card continua selecionado)
    if (m_interface.selecionarCardHUD(pos, disponiveis, m_selecionado))
    {
        m_arrastando = true;
        m_posMouse = pos;
        return;
    }

    // Clicou no mapa com um card já selecionado: posiciona
    posicionarSelecionado(pos);
}

bool Aplicacao::celulaEm(sf::Vector2f pos, int &linha, int &coluna) const
{
    linha = static_cast<int>(std::floor(pos.y / Mapa::TAMANHO_TILE)) - Mapa::LINHAS_HUD;
    coluna = static_cast<int>(std::floor(pos.x / Mapa::TAMANHO_TILE)) - Mapa::COLUNA_INICIO_JOGO;
    return m_partida && m_partida->getTabuleiro().posicao_valida(linha, coluna);
}

bool Aplicacao::podePosicionar(int linha, int coluna)
{
    if (!m_partida || m_selecionado.empty())
        return false;

    Tabuleiro &tabuleiro = m_partida->getTabuleiro();
    if (!tabuleiro.posicao_valida(linha, coluna) || tabuleiro.get_defensor(linha, coluna))
        return false;

    try
    {
        Defensor *d = FabricaDeEntidades::criar_defensor(m_selecionado); // só para ler o custo
        const int custo = d->get_custo();
        delete d;
        return m_partida->getEconomia().getSaldo() >= custo;
    }
    catch (const std::exception &)
    {
        return false;
    }
}

void Aplicacao::soltarArrasto(sf::Vector2f pos)
{
    if (!m_arrastando)
        return;
    m_arrastando = false;

    if (m_estado != Estado::Jogando || !m_partida)
        return;

    // Soltou ainda na faixa do HUD: foi só um clique no card, ele continua selecionado
    if (pos.y < Mapa::LINHAS_HUD * Mapa::TAMANHO_TILE)
        return;

    // Soltou no mapa: posiciona (se não der, só cancela) e solta o card
    posicionarSelecionado(pos);
    m_selecionado.clear();
}

bool Aplicacao::posicionarSelecionado(sf::Vector2f pos)
{
    if (!m_partida || m_selecionado.empty())
        return false;

    int linha = 0, coluna = 0;
    if (!celulaEm(pos, linha, coluna))
        return false;

    Tabuleiro &tabuleiro = m_partida->getTabuleiro();
    if (tabuleiro.get_defensor(linha, coluna))
    {
        std::cout << "[aviso] celula ocupada\n";
        return false;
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
            return false;
        }

        tabuleiro.validar_e_posicionar(novo, linha, coluna);
        posicionado = true;
        economia.removerSaldo(custo);
        std::cout << "[posicionado] " << m_selecionado << " em (" << linha << ", " << coluna << ")\n";
    }
    catch (const std::exception &e)
    {
        if (novo && !posicionado)
            delete novo;
        std::cout << "[aviso] " << e.what() << "\n";
    }
    return posicionado;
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