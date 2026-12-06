#include "core/telas/GerenciadorDeTelas.h"
#include "core/telas/TelaComoJogar.h"
#include "core/interface.h"
#include <string>
#include <vector>

namespace {
    const sf::Color AMARELO(255, 220, 60);
    const sf::Color CINZA_CLARO(190, 190, 230);
    const sf::Color FUNDO_CARD(22, 22, 66);
    const sf::Color BORDA_CARD(88, 88, 170);

    const sf::FloatRect PAINEL({107.f, 94.f}, {586.f, 392.f});

    // ----- Botões de baixo -----
    const sf::FloatRect AREA_JOGAR({210.f, 497.f}, {180.f, 40.f});
    const sf::FloatRect AREA_VOLTAR({410.f, 497.f}, {180.f, 40.f});
    const sf::FloatRect AREA_VOLTAR_SOZINHO({310.f, 497.f}, {180.f, 40.f});

    // ----- Os 4 passos (grade 2x2) -----
    struct Passo {
        std::string numero, titulo, linha1, linha2;
    };
    const std::vector<Passo> PASSOS = {
        {"1", "Escolha um defensor", "Clique em um card ou",   "pressione 1 a 4."},
        {"2", "Posicione no mapa",   "Arraste ou clique numa", "posição livre do mapa."},
        {"3", "Junte fichas do RU",  "Use fichas do RU para",  "contratar defensores."},
        {"4", "Proteja o núcleo",    "Inimigo que chega ao",   "núcleo reduz sua vida."},
    };
    constexpr float X_COL_PASSO[2] = {127.f, 407.f};
    constexpr float Y_LIN_PASSO[2] = {155.f, 216.f};
    constexpr float L_PASSO = 267.f;
    constexpr float A_PASSO = 55.f;

    // ----- Os 4 defensores (grade 2x2) -----
    struct Defensor {
        std::string imagem, nome, linha1, linha2;
        sf::Vector2f centro;     // centro do sprite
        float xTexto;
    };
    const std::vector<Defensor> DEFENSORES = {
        {"aluno.png",      "Estudante de Informática", "Dispara projéteis contra", "os inimigos da sua linha.",  {148.f, 339.f}, 180.f},
        {"Professor.png",  "Professor de Cálculo",     "Dano alto no inimigo mais", "próximo, mas age devagar.", {421.f, 339.f}, 460.f},
        {"Monitor.png",    "Monitor da Turma",         "Cura os defensores ao",    "redor, até nas diagonais.",  {145.f, 400.f}, 180.f},
        {"cozinheiro.png", "Cozinheiro do RU",         "Gera fichas do RU aos",    "poucos para comprar mais.",  {421.f, 400.f}, 460.f},
    };

    // ----- Rodapé de atalhos -----
    struct Atalho {
        std::string tecla, texto;
        float xCaixa, largura, xTexto;
    };
    const std::vector<Atalho> ATALHOS = {
        {"1-4", "Escolher",  190.f, 36.f, 234.f},
        {"P",   "Pausar",    316.f, 16.f, 338.f},
        {"R",   "Reiniciar", 410.f, 16.f, 432.f},
        {"H",   "Ajuda",     518.f, 16.f, 540.f},
        {"S",   "Sair",      606.f, 16.f, 628.f},
    };

    void caixa(sf::RenderWindow& janela, sf::FloatRect r, sf::Color fundo, sf::Color borda) {
        sf::RectangleShape s(r.size);
        s.setPosition(r.position);
        s.setFillColor(fundo);
        s.setOutlineColor(borda);
        s.setOutlineThickness(1.f);
        janela.draw(s);
    }

    void linhaHorizontal(sf::RenderWindow& janela, float x, float y, float largura) {
        sf::RectangleShape s({largura, 1.f});
        s.setPosition({x, y});
        s.setFillColor(BORDA_CARD);
        janela.draw(s);
    }
}

TelaComoJogar::TelaComoJogar(GerenciadorDeTelas& gerenciador, Interface& interface)
    : Tela(gerenciador, interface),
      m_continuar{sf::FloatRect({300.f, 497.f}, {200.f, 40.f}), "VOLTAR", "ESC"} {}

bool TelaComoJogar::desenhaJogoAoFundo() const {
    const Estado origem = m_gerenciador.getOrigemComoJogar();
    return origem == Estado::Jogando || origem == Estado::Pausado;
}

void TelaComoJogar::desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) {
    ComponentesTela& ui = m_gerenciador.ui();

    m_interface.desenharCamadaEscura(janela, 150);
    ui.painel(janela, PAINEL);
    ui.titulo(janela, "COMO JOGAR", 28, {400.f, 129.f}, AMARELO);   // 5 argumentos: com contorno

    // ----- Passos -----
    for (int i = 0; i < 4; ++i) {
        const Passo& p = PASSOS[i];
        const float x = X_COL_PASSO[i % 2];
        const float y = Y_LIN_PASSO[i / 2];

        caixa(janela, {{x, y}, {L_PASSO, A_PASSO}}, FUNDO_CARD, BORDA_CARD);
        caixa(janela, {{x + 10.f, y + A_PASSO / 2.f - 12.f}, {24.f, 24.f}}, FUNDO_CARD, AMARELO);
        ui.titulo(janela, p.numero, 14, {x + 22.f, y + A_PASSO / 2.f}, AMARELO, 0.f);

        ui.textoEsquerda(janela, p.titulo, 14, {x + 44.f, y + 13.f}, sf::Color::White);
        ui.textoEsquerda(janela, p.linha1, 12, {x + 44.f, y + 30.f}, CINZA_CLARO);
        if (!p.linha2.empty()) {
            ui.textoEsquerda(janela, p.linha2, 12, {x + 44.f, y + 43.f}, CINZA_CLARO);
        }
    }

    // ----- Defensores -----
    ui.textoEsquerda(janela, "DEFENSORES", 13, {127.f, 292.f}, AMARELO, true);
    linhaHorizontal(janela, 127.f, 304.f, 546.f);

    for (const Defensor& d : DEFENSORES) {
        ui.sprite(janela, d.imagem, d.centro, 44.f, false);
        ui.textoEsquerda(janela, d.nome,   14, {d.xTexto, d.centro.y - 15.f}, AMARELO, true);
        ui.textoEsquerda(janela, d.linha1, 12, {d.xTexto, d.centro.y + 1.f},  CINZA_CLARO);
        ui.textoEsquerda(janela, d.linha2, 12, {d.xTexto, d.centro.y + 14.f}, CINZA_CLARO);
    }

    // ----- Atalhos -----
    linhaHorizontal(janela, 127.f, 439.f, 546.f);
    ui.textoEsquerda(janela, "ATALHOS", 10, {127.f, 458.f}, CINZA_CLARO);
    for (const Atalho& a : ATALHOS) {
        const bool longa = a.tecla.size() > 1;
        caixa(janela, {{a.xCaixa, 450.f}, {a.largura, 16.f}}, FUNDO_CARD, longa ? BORDA_CARD : AMARELO);
        ui.titulo(janela, a.tecla, 9, {a.xCaixa + a.largura / 2.f, 458.f},
                  longa ? sf::Color::White : AMARELO, 0.f);
        ui.textoEsquerda(janela, a.texto, 12, {a.xTexto, 458.f}, sf::Color::White);
    }

    // ----- Botões -----
    const bool comecando = (m_gerenciador.getOrigemComoJogar() == Estado::Menu);
    if (comecando) {
        ui.botaoTecla(janela, AREA_JOGAR,  "ENTER", "JOGAR",  AREA_JOGAR.contains(mouse));
        ui.botaoTecla(janela, AREA_VOLTAR, "ESC",   "VOLTAR", AREA_VOLTAR.contains(mouse));
    } else {
        ui.botaoTecla(janela, AREA_VOLTAR_SOZINHO, "ESC", "VOLTAR", AREA_VOLTAR_SOZINHO.contains(mouse));
    }
}

void TelaComoJogar::tratarClique(sf::Vector2f pos) {
    if (m_gerenciador.getOrigemComoJogar() == Estado::Menu) {
        if (AREA_JOGAR.contains(pos)) {
            m_gerenciador.continuarDoComoJogar();   // começa o jogo
        } else if (AREA_VOLTAR.contains(pos)) {
            m_gerenciador.voltarDoComoJogar();      // volta para a escolha de modo
        }
    } else if (AREA_VOLTAR_SOZINHO.contains(pos)) {
        m_gerenciador.voltarDoComoJogar();          // volta para o jogo/pause
    }
}

void TelaComoJogar::tratarTecla(sf::Keyboard::Key tecla) {
    if (tecla == sf::Keyboard::Key::Enter) {
        m_gerenciador.continuarDoComoJogar();
    } else if (tecla == sf::Keyboard::Key::Escape ||
               tecla == sf::Keyboard::Key::Backspace ||
               tecla == sf::Keyboard::Key::H) {
        m_gerenciador.voltarDoComoJogar();
    }
}