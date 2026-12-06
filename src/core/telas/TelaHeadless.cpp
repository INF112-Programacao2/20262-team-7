#include "core/telas/GerenciadorDeTelas.h"
#include "core/telas/TelaHeadless.h"
#include "core/telas/ComponentesTela.h"
#include "core/interface.h"
#include <string>

namespace {
    // Ícone do relatório com o check verde (assets/imagens/)
    const std::string IMG_RELATORIO_OK = "relatorio_check.png";   // ajuste aqui se o arquivo tiver outro nome

    const sf::Color AMARELO(255, 220, 60);

    // Medidas do design, em unidades do jogo (800x600)
    const sf::FloatRect PAINEL({210.f, 150.f}, {380.f, 320.f});
    const sf::FloatRect AREA_CONFETES({320.f, 168.f}, {160.f, 76.f});
    const sf::FloatRect CAIXA_CAMINHO({300.f, 343.f}, {200.f, 28.f});
    const sf::FloatRect AREA_VOLTAR({248.f, 380.f}, {144.f, 44.f});
    const sf::FloatRect AREA_SAIR({408.f, 380.f}, {144.f, 44.f});

    const sf::Vector2f CENTRO_ICONE{400.f, 213.f};
    constexpr float TAMANHO_ICONE = 60.f;
    constexpr unsigned TAMANHO_TITULO = 21;      // = 32 px na janela de 1200x900
    constexpr unsigned TAMANHO_TEXTO = 13;
    constexpr float LARGURA_MAX_TEXTO = 340.f;   // texto comprido diminui para caber no painel
    constexpr unsigned SEMENTE_CONFETES = 31;    // a mesma semente dá sempre os mesmos confetes

    sf::Vector2f centroDe(const sf::FloatRect& r) {
        return {r.position.x + r.size.x / 2.f, r.position.y + r.size.y / 2.f};
    }
}

TelaHeadless::TelaHeadless(GerenciadorDeTelas& gerenciador, Interface& interface)
    : Tela(gerenciador, interface),
      m_voltar{AREA_VOLTAR, "VOLTAR"},
      m_sair{AREA_SAIR, "SAIR"} {}

void TelaHeadless::desenhar(sf::RenderWindow& janela, sf::Vector2f /*mouse*/) {
    ComponentesTela& ui = m_gerenciador.ui();

    m_interface.desenharCamadaEscura(janela, 150);
    ui.painel(janela, PAINEL);

    // Ícone com confetes em volta (os confetes ficam por baixo)
    ui.confetes(janela, AREA_CONFETES, SEMENTE_CONFETES, true);
    ui.sprite(janela, IMG_RELATORIO_OK, CENTRO_ICONE, TAMANHO_ICONE, false);

    // Título em duas linhas
    ui.titulo(janela, "RELATÓRIO", TAMANHO_TITULO, {400.f, 271.f}, AMARELO);
    ui.titulo(janela, "GERADO!",   TAMANHO_TITULO, {400.f, 297.f}, AMARELO);

    ui.textoCorpo(janela, "O arquivo foi salvo com sucesso.", TAMANHO_TEXTO,
                  {400.f, 331.f}, sf::Color::White, LARGURA_MAX_TEXTO);

    // Onde achar o relatório (caminho a partir da raiz do projeto)
    ui.caixaIcone(janela, CAIXA_CAMINHO);
    ui.textoCorpo(janela, ExecutorHeadless::getCaminhoSaida(), TAMANHO_TEXTO,
                  centroDe(CAIXA_CAMINHO), AMARELO, CAIXA_CAMINHO.size.x - 16.f);

    // Botões: o amarelo é o que o Enter vai confirmar (a etiqueta ESC avisa que o Esc também volta)
    ui.botaoTecla(janela, m_voltar.area, "ESC", m_voltar.texto, m_destacado == 0);
    ui.botaoTecla(janela, m_sair.area,   "S",   m_sair.texto,   m_destacado == 1);
}

void TelaHeadless::voltar() {
    m_gerenciador.mudarEstado(Estado::Inicial);
}

void TelaHeadless::sair() {
    m_gerenciador.fechar();
}

void TelaHeadless::tratarClique(sf::Vector2f pos) {
    if (m_voltar.area.contains(pos)) {
        voltar();
    } else if (m_sair.area.contains(pos)) {
        sair();
    }
}

void TelaHeadless::tratarTecla(sf::Keyboard::Key tecla) {
    using K = sf::Keyboard::Key;

    if (tecla == K::Escape) {
        voltar();
    } else if (tecla == K::S) {
        sair();
    } else if (tecla == K::Enter) {
        if (m_destacado == 0) voltar();
        else sair();
    } else if (tecla == K::Left || tecla == K::Up) {
        m_destacado = 0;
    } else if (tecla == K::Right || tecla == K::Down) {
        m_destacado = 1;
    }
}

void TelaHeadless::tratarMouseMovido(sf::Vector2f pos) {
    // O destaque segue o mouse quando ele passa por cima de um dos botões
    if (m_voltar.area.contains(pos)) {
        m_destacado = 0;
    } else if (m_sair.area.contains(pos)) {
        m_destacado = 1;
    }
}