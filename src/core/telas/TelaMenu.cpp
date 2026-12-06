#include "core/telas/GerenciadorDeTelas.h"
#include "core/telas/TelaMenu.h"
#include "core/interface.h"
#include "Headless/ExecutorHeadless.h"
#include <iostream>

namespace {
    // O modo headless le este arquivo e grava o resultado no outro
    const std::string ARQUIVO_ENTRADA = "headless/entrada.txt";
    const std::string ARQUIVO_SAIDA   = "headless/saida.txt";

    // Imagens usadas nos cartoes (assets/imagens/)
    const std::string IMG_ALUNO     = "aluno.png";
    const std::string IMG_INIMIGO   = "prova_surpresa.png";
    const std::string IMG_RELATORIO = "relatorio.png";   // ajuste aqui se o arquivo tiver outro nome

    // Medidas do design, em unidades do jogo (800x600)
    const sf::FloatRect PAINEL_TITULO({120.f, 50.f}, {560.f, 90.f});
    const sf::FloatRect CARTAO_INTERATIVO({80.f, 175.f}, {290.f, 300.f});
    const sf::FloatRect CARTAO_HEADLESS({430.f, 175.f}, {290.f, 300.f});
    const sf::FloatRect AREA_VOLTAR({300.f, 510.f}, {200.f, 44.f});

    constexpr unsigned TAMANHO_TITULO = 27;        // = 40 px na janela de 1200x900
    constexpr unsigned TAMANHO_DESCRICAO = 19;
    constexpr float LARGURA_DESCRICAO = 276.f;     // o cartao tem 290: sobra uma folga para a borda
    constexpr float Y_LINHA_1 = 192.f;             // linhas da descricao, a partir do topo do cartao
    constexpr float Y_LINHA_2 = 216.f;

    sf::Vector2f centroDe(const sf::FloatRect& r) {
        return {r.position.x + r.size.x / 2.f, r.position.y + r.size.y / 2.f};
    }

    // Partes de um cartao, em relacao ao canto dele
    sf::FloatRect caixaDoIcone(const sf::FloatRect& cartao) {
        return sf::FloatRect({cartao.position.x + 75.f, cartao.position.y + 62.f}, {140.f, 100.f});
    }
    sf::FloatRect etiquetaDaTecla(const sf::FloatRect& cartao) {
        return sf::FloatRect({cartao.position.x + 93.f, cartao.position.y + 250.f}, {104.f, 28.f});
    }
}

TelaMenu::TelaMenu(GerenciadorDeTelas& gerenciador, Interface& interface)
    : Tela(gerenciador, interface),
      m_interativo(CARTAO_INTERATIVO),
      m_headless(CARTAO_HEADLESS),
      m_voltar{AREA_VOLTAR, "VOLTAR"} {}

void TelaMenu::desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) {
    ComponentesTela& ui = m_gerenciador.ui();

    m_interface.desenharCamadaEscura(janela, 150);

    // Titulo
    ui.painel(janela, PAINEL_TITULO);
    ui.titulo(janela, "ESCOLHA O MODO", TAMANHO_TITULO, centroDe(PAINEL_TITULO));

    // ----- Cartao Interativo -----
    const bool selInterativo = (m_destacado == 0);
    ui.cartao(janela, m_interativo, "INTERATIVO", selInterativo);

    const sf::FloatRect caixaI = caixaDoIcone(m_interativo);
    const sf::Vector2f cI = centroDe(caixaI);
    ui.caixaIcone(janela, caixaI);
    ui.sprite(janela, IMG_ALUNO,   {cI.x - 18.f, cI.y - 14.f}, 60.f, false);  // o aluno de um lado...
    ui.sprite(janela, IMG_INIMIGO, {cI.x + 33.f, cI.y + 2.f},  60.f, false);  // ...e o inimigo do outro

    const float xI = centroDe(m_interativo).x;
    ui.textoCorpo(janela, "Você joga em tempo real,", TAMANHO_DESCRICAO,
                  {xI, m_interativo.position.y + Y_LINHA_1}, sf::Color::White, LARGURA_DESCRICAO);
    ui.textoCorpo(janela, "posicionando os defensores.", TAMANHO_DESCRICAO,
                  {xI, m_interativo.position.y + Y_LINHA_2}, sf::Color::White, LARGURA_DESCRICAO);
    ui.etiquetaTecla(janela, etiquetaDaTecla(m_interativo), "[1]", selInterativo);

    // ----- Cartao Headless -----
    const bool selHeadless = (m_destacado == 1);
    ui.cartao(janela, m_headless, "HEADLESS", selHeadless);

    const sf::FloatRect caixaH = caixaDoIcone(m_headless);
    ui.caixaIcone(janela, caixaH);
    ui.sprite(janela, IMG_RELATORIO, centroDe(caixaH), 72.f, false);

    const float xH = centroDe(m_headless).x;
    if (m_linhaHeadless1.empty()) {
        ui.textoCorpo(janela, "Simulação automática, sem", TAMANHO_DESCRICAO,
                      {xH, m_headless.position.y + Y_LINHA_1}, sf::Color::White, LARGURA_DESCRICAO);
        ui.textoCorpo(janela, "janela. Gera um relatório.", TAMANHO_DESCRICAO,
                      {xH, m_headless.position.y + Y_LINHA_2}, sf::Color::White, LARGURA_DESCRICAO);
    } else {
        // Deu erro no headless: a mensagem aparece no lugar da descricao (diminui se for comprida)
        ui.textoCorpo(janela, m_linhaHeadless1, TAMANHO_DESCRICAO,
                      {xH, m_headless.position.y + Y_LINHA_1}, m_corHeadless, LARGURA_DESCRICAO);
        ui.textoCorpo(janela, m_linhaHeadless2, TAMANHO_DESCRICAO,
                      {xH, m_headless.position.y + Y_LINHA_2}, sf::Color::White, LARGURA_DESCRICAO);
    }
    ui.etiquetaTecla(janela, etiquetaDaTecla(m_headless), "[2]", selHeadless);

    // ----- Voltar -----
    ui.botaoTecla(janela, m_voltar.area, "ESC", m_voltar.texto, m_voltar.area.contains(mouse));
}

void TelaMenu::escolher(int modo) {
    m_destacado = modo;

    if (modo == 0) {
        m_linhaHeadless1.clear();
        m_linhaHeadless2.clear();
        m_gerenciador.mudarEstado(Estado::ComoJogar); // Interativo: vai para as instruções
    } else {
        executarHeadless();                           // Headless: roda o arquivo e mostra o resultado
    }
}

void TelaMenu::voltar() {
    m_gerenciador.mudarEstado(Estado::Inicial);
}

void TelaMenu::tratarClique(sf::Vector2f pos) {
    if (m_interativo.contains(pos)) {
        escolher(0);
    } else if (m_headless.contains(pos)) {
        escolher(1);
    } else if (m_voltar.area.contains(pos)) {
        voltar();
    }
}

void TelaMenu::tratarTecla(sf::Keyboard::Key tecla) {
    using K = sf::Keyboard::Key;

    if (tecla == K::Num1 || tecla == K::Numpad1) {
        escolher(0);
    } else if (tecla == K::Num2 || tecla == K::Numpad2) {
        escolher(1);
    } else if (tecla == K::Enter) {
        escolher(m_destacado);           // o Enter confirma o cartao em destaque
    } else if (tecla == K::Left || tecla == K::Up) {
        m_destacado = 0;
    } else if (tecla == K::Right || tecla == K::Down) {
        m_destacado = 1;
    } else if (tecla == K::Escape) {
        voltar();
    }
}

void TelaMenu::tratarMouseMovido(sf::Vector2f pos) {
    // O destaque segue o mouse quando ele passa por cima de um dos dois cartoes
    if (m_interativo.contains(pos)) {
        m_destacado = 0;
    } else if (m_headless.contains(pos)) {
        m_destacado = 1;
    }
}

void TelaMenu::executarHeadless() {
    // Le headless/entrada.txt e grava headless/saida.txt
    const ResultadoHeadless r = ExecutorHeadless::executar(ARQUIVO_ENTRADA, ARQUIVO_SAIDA);

    if (!r.ok) {
        // Deu erro: fica nesta tela para o jogador ver o que aconteceu
        m_linhaHeadless1 = "Erro no modo headless";
        m_linhaHeadless2 = r.mensagem;
        m_corHeadless = sf::Color(255, 90, 90);
        std::cout << "[headless] ERRO: " << r.mensagem << "\n";
        return;
    }

    // Arquivo gravado: volta para a tela inicial
    std::cout << "[headless] " << r.resultado << " (gravado em " << ARQUIVO_SAIDA << ")\n";
    m_gerenciador.mudarEstado(Estado::Inicial);
}