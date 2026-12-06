#include "core/telas/GerenciadorDeTelas.h"
#include "core/interface.h"
#include "core/telas/TelaInicial.h"

namespace {
    // Imagens em assets/imagens/
    const std::string IMG_ESTUDANTE  = "aluno.png";
    const std::string IMG_MONITOR    = "Monitor.png";
    const std::string IMG_PROFESSOR  = "Professor.png";
    const std::string IMG_COZINHEIRO = "cozinheiro.png";
    const std::string IMG_PROVA      = "prova_surpresa.png";
    const std::string IMG_REPROVACAO = "reprovacao.png";
    const std::string IMG_PRAZO      = "prazo_de_entrega.png";

    const sf::FloatRect PAINEL_TITULO({121.f, 87.f}, {558.f, 188.f});
    const sf::FloatRect FAIXA_SUBTITULO({128.f, 227.f}, {544.f, 40.f});

    constexpr unsigned TAMANHO_TITULO = 41;     
    constexpr unsigned TAMANHO_SUBTITULO = 16;

    constexpr float X_BOTAO = 270.f;
    constexpr float L_BOTAO = 260.f;
    constexpr float A_BOTAO = 50.f;
    constexpr float Y_PRIMEIRO = 335.f;
    constexpr float PASSO_BOTAO = 66.f;

    const sf::Color AMARELO(255, 220, 60);
    const sf::Color AZUL_ESCURO(38, 36, 92);

    sf::FloatRect areaDoBotao(int i) {
        return sf::FloatRect({X_BOTAO, Y_PRIMEIRO + PASSO_BOTAO * i}, {L_BOTAO, A_BOTAO});
    }
}

TelaInicial::TelaInicial(GerenciadorDeTelas& gerenciador, Interface& interface)
    : Tela(gerenciador, interface),
      m_jogar{areaDoBotao(0), "JOGAR", "SPACE"},
      m_comoJogar{areaDoBotao(1), "COMO JOGAR", "H"},
      m_sair{areaDoBotao(2), "SAIR", "S"} {}

void TelaInicial::desenhar(sf::RenderWindow& janela, sf::Vector2f /*mouse*/) {
    ComponentesTela& ui = m_gerenciador.ui();

    // Escurece o mapa (antes dos sprites, para eles não escurecerem)
    m_interface.desenharCamadaEscura(janela, 150);

    // ----- Título: painel, duas linhas e a faixa amarela -----
    ui.painel(janela, PAINEL_TITULO);
    ui.titulo(janela, "TOWER",   TAMANHO_TITULO, {400.f, 130.f}, AMARELO, 2.f);
    ui.titulo(janela, "DEFENSE", TAMANHO_TITULO, {400.f, 183.f}, AMARELO, 2.f);

    sf::RectangleShape faixa(FAIXA_SUBTITULO.size);
    faixa.setPosition(FAIXA_SUBTITULO.position);
    faixa.setFillColor(AMARELO);
    janela.draw(faixa);
    ui.titulo(janela, "DEFENDA A UFV!", TAMANHO_SUBTITULO,
              {400.f, FAIXA_SUBTITULO.position.y + FAIXA_SUBTITULO.size.y / 2.f},
              AZUL_ESCURO, 0.f);                    

    // ----- Botões: mesmo estilo do menu -----
    const Botao* botoes[] = {&m_jogar, &m_comoJogar, &m_sair};
    for (int i = 0; i < 3; ++i) {
        ui.botaoTecla(janela, botoes[i]->area, botoes[i]->tecla, botoes[i]->texto, m_destacado == i);
    }

    // ----- Defensores à esquerda, inimigos à direita -----
    ui.sprite(janela, IMG_ESTUDANTE,  {57.f, 383.f},  52.f, false);
    ui.sprite(janela, IMG_MONITOR,    {133.f, 433.f}, 52.f, false);
    ui.sprite(janela, IMG_PROFESSOR,  {55.f, 487.f},  52.f, false);
    ui.sprite(janela, IMG_COZINHEIRO, {132.f, 530.f}, 52.f, false);
    ui.sprite(janela, IMG_PROVA,      {743.f, 393.f}, 52.f, false);
    ui.sprite(janela, IMG_REPROVACAO, {668.f, 461.f}, 66.f, false);
    ui.sprite(janela, IMG_PRAZO,      {743.f, 530.f}, 52.f, false);
}

void TelaInicial::acionar(int indice) {
    if (indice == 0)      m_gerenciador.mudarEstado(Estado::Menu);
    else if (indice == 1) m_gerenciador.mudarEstado(Estado::ComoJogar);
    else                  m_gerenciador.fechar();
}

void TelaInicial::tratarClique(sf::Vector2f pos) {
    if (m_jogar.area.contains(pos))          acionar(0);
    else if (m_comoJogar.area.contains(pos)) acionar(1);
    else if (m_sair.area.contains(pos))      acionar(2);
}

void TelaInicial::tratarMouseMovido(sf::Vector2f pos) {
    if (m_jogar.area.contains(pos))          m_destacado = 0;
    else if (m_comoJogar.area.contains(pos)) m_destacado = 1;
    else if (m_sair.area.contains(pos))      m_destacado = 2;
}

void TelaInicial::tratarTecla(sf::Keyboard::Key tecla) {
    using K = sf::Keyboard::Key;
    if (tecla == K::Up)           m_destacado = (m_destacado + 2) % 3;
    else if (tecla == K::Down)    m_destacado = (m_destacado + 1) % 3;
    else if (tecla == K::Enter)   acionar(m_destacado);
    else if (tecla == K::Space)   acionar(0);   // JOGAR
    else if (tecla == K::H)       acionar(1);   // COMO JOGAR
    else if (tecla == K::S)       acionar(2);   // SAIR
}