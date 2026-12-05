#include "core/interface.h"
#include <algorithm>
#include <exception>
#include <iostream>
#include "Tabuleiro.h"
#include "FabricaDeEntidades.h"
#include "Defensor.h"
#include "Inimigo.h"
#include "Projetil.h"
#include "ControlarPartida/Partida.h"
#include "ControlarPartida/Economia.h"
#include "ControlarPartida/Nucleo.h"

namespace {
    // get_nome() de cada personagem -> arquivo em assets/imagens/
    const std::map<std::string, std::string> IMAGEM_DO_PERSONAGEM = {
        {"Estudante de Informática", "aluno.png"},
        {"Professor de Cálculo",     "Professor.png"},
        {"Monitor da Turma",         "Monitor.png"},
        {"Cozinheiro do RU",         "cozinheiro.png"},
        {"Prova Surpresa",           "prova_surpresa.png"},
        {"Prazo de Entrega",         "prazo_de_entrega.png"},
        {"Reprovação",               "reprovacao.png"},
    };

    // Celula do Tabuleiro (linha, coluna) -> centro dela na janela, em pixels
    float pixelX(double coluna) {
        return (Mapa::COLUNA_INICIO_JOGO + static_cast<float>(coluna) + 0.5f) * Mapa::TAMANHO_TILE;
    }
    float pixelY(int linha) {
        return (Mapa::LINHAS_HUD + linha + 0.5f) * Mapa::TAMANHO_TILE;
    }
}

Interface::Interface() {
    // Defensores (linha 7)
    m_personagens.push_back({"aluno.png",      7,  6});
    m_personagens.push_back({"Professor.png",  7,  8});
    m_personagens.push_back({"Monitor.png",    7, 10});
    m_personagens.push_back({"cozinheiro.png", 7, 12});

    // Inimigos (linha 3)
    m_personagens.push_back({"prova_surpresa.png",   3,  7});
    m_personagens.push_back({"prazo_de_entrega.png", 3,  9});
    m_personagens.push_back({"reprovacao.png",       3, 11});

    // Nucleo (ultima linha jogavel, antes do lago)
    m_personagens.push_back({"nucleo.png", 10, 9});

    // Carrega as imagens uma unica vez (se alguma faltar, lanca excecao aqui)
    for (const Personagem& p : m_personagens) {
        textura(p.imagem);
    }
    
    textura("ficha.ru.png");

    const std::string fonte = DIR_FONTES + "PixelifySans-Bold.ttf";
    if (!m_fonte.openFromFile(fonte)) {
        throw ImagemNaoEncontradaException(fonte); 
    }

    const std::string fonteNumeros = DIR_FONTES + "PressStart2P-Regular.ttf";
    if (!m_fonteNumeros.openFromFile(fonteNumeros)) {
        throw ImagemNaoEncontradaException(fonteNumeros);
    }
    m_fonteNumeros.setSmooth(false);
}

const sf::Texture& Interface::textura(const std::string& arquivo) {
    auto it = m_texturas.find(arquivo);
    if (it != m_texturas.end()) return it->second;

    const std::string caminho = Mapa::DIR_IMAGENS + arquivo;
    sf::Texture tex;
    if (!tex.loadFromFile(caminho)) {
        throw ImagemNaoEncontradaException(caminho);
    }
    tex.setSmooth(false); // pixel art
    std::cout << "[OK] " << arquivo << " carregada com sucesso!" << std::endl;
    return m_texturas.emplace(arquivo, std::move(tex)).first->second;
}

void Interface::desenharImagem(sf::RenderWindow& janela, const std::string& arquivo, float x, float y, float tamanho, std::uint8_t opacidade) {
    const sf::Texture& tex = textura(arquivo);
    sf::Sprite sprite(tex);

    // Ajusta a imagem (32x32 ou 96x96) para caber em 'tamanho' x 'tamanho'
    sf::Vector2u t = tex.getSize();
    float escala = tamanho / static_cast<float>(std::max(t.x, t.y));
    sprite.setScale({escala, escala});

    // Centraliza no ponto
    sprite.setOrigin({t.x / 2.0f, t.y / 2.0f});
    sprite.setPosition({x, y});
    sprite.setColor(sf::Color(255, 255, 255, opacidade));

    janela.draw(sprite);
}

void Interface::desenharArrasto(sf::RenderWindow& janela, const std::string& id, sf::Vector2f pos,
                                bool temCelula, int linha, int coluna, bool pode) {
    // Célula de destino: verde se dá para posicionar, vermelha se não
    if (temCelula) {
        const sf::Color cor = pode ? sf::Color(80, 255, 80) : sf::Color(255, 60, 60);

        sf::RectangleShape celula({Mapa::TAMANHO_TILE, Mapa::TAMANHO_TILE});
        celula.setPosition({(Mapa::COLUNA_INICIO_JOGO + coluna) * Mapa::TAMANHO_TILE,
                            (Mapa::LINHAS_HUD + linha) * Mapa::TAMANHO_TILE});
        celula.setFillColor(sf::Color(cor.r, cor.g, cor.b, 90));
        celula.setOutlineColor(sf::Color(cor.r, cor.g, cor.b, 220));
        celula.setOutlineThickness(-2.f);
        janela.draw(celula);
    }

    // Defensor semitransparente seguindo o mouse
    const std::string arquivo = imagemDoDefensor(id);
    if (!arquivo.empty()) {
        desenharImagem(janela, arquivo, pos.x, pos.y, Mapa::TAMANHO_TILE, 180);
    }
}

void Interface::desenhar(sf::RenderWindow& janela) {
    for (const Personagem& p : m_personagens) {
        desenharImagem(janela, p.imagem, pixelX(p.coluna - Mapa::COLUNA_INICIO_JOGO + 0.0), pixelY(p.linha - Mapa::LINHAS_HUD));
    }
}

void Interface::desenharTabuleiro(sf::RenderWindow& janela, const Tabuleiro& tabuleiro) {
    for (int l = 0; l < tabuleiro.get_linhas(); l++) {
        // Defensores: um por celula
        for (int c = 0; c < tabuleiro.get_colunas(); c++) {
            Defensor* d = tabuleiro.get_defensor(l, c);
            if (d) {
                desenharImagem(janela, IMAGEM_DO_PERSONAGEM.at(d->get_nome()), pixelX(c), pixelY(l));
            }
        }

        // Inimigos: a coluna e double (eles andam aos poucos)
        for (Inimigo* i : tabuleiro.get_inimigos_na_linha(l)) {
            desenharImagem(janela, IMAGEM_DO_PERSONAGEM.at(i->get_nome()), pixelX(i->get_coluna()), pixelY(l));
        }
    }

    // Projeteis: bolinha amarela
    sf::CircleShape bola(5.0f);
    bola.setOrigin({5.0f, 5.0f});
    bola.setFillColor(sf::Color(255, 220, 0));
    for (Projetil* p : tabuleiro.get_projeteis()) {
        if (!p->esta_ativo()) continue;
        bola.setPosition({pixelX(p->get_coluna()), pixelY(p->get_linha())});
        janela.draw(bola);
    }
}

void Interface::desenharHUD(sf::RenderWindow& janela, Partida& partida) {
    auto desenharBox = [&](float x, float y, float largura, float altura) {
        sf::RectangleShape fundo({largura, altura});
        fundo.setPosition({x, y});
        fundo.setFillColor(sf::Color(0, 0, 0, 160));
        fundo.setOutlineColor(sf::Color(255, 255, 255, 60));
        fundo.setOutlineThickness(1.f);
        janela.draw(fundo);
    };

    auto configurarTexto = [&](sf::Text& texto, float x, float y, sf::Color cor = sf::Color::White) {
        texto.setFillColor(cor);
        texto.setOutlineColor(sf::Color::Black);
        texto.setOutlineThickness(2.f);
        texto.setPosition({x, y});
    };

    const float hudY = 12.f;
    const float hudAltura = 38.f;
    const float centroIconeY = hudY + hudAltura / 2.f;

    // 1. Saldo (Fichas do RU)
    desenharBox(10.f, hudY, 110.f, hudAltura);
    desenharImagem(janela, "ficha.ru.png", 30.f, centroIconeY);

    sf::Text saldo(m_fonte, std::to_string(partida.getEconomia().getSaldo()), 22);
    configurarTexto(saldo, 52.f, hudY + 5.f, sf::Color(255, 225, 90));
    janela.draw(saldo);

    // 2. Vida do Núcleo
    const int vidaAtual = partida.getNucleo().getVidaAtual();
    const int vidaMax = partida.getNucleo().getVidaMaxima();

    desenharBox(130.f, hudY, 125.f, hudAltura);
    desenharImagem(janela, "nucleo.png", 150.f, centroIconeY);

    sf::Color corVida = (vidaAtual <= vidaMax * 0.3f)
                            ? sf::Color(255, 90, 90)   // Vermelho em perigo
                            : sf::Color::White;

    sf::Text vida(m_fonte, std::to_string(vidaAtual) + "/" + std::to_string(vidaMax), 22);
    configurarTexto(vida, 172.f, hudY + 5.f, corVida);
    janela.draw(vida);
}

sf::FloatRect Interface::areaCard(int indice) const {
    const float inicioX = 280.f; // Depois da caixa 10/10, sem sobrepor
    const float topoY   = 14.f;
    const float largura = 64.f;
    const float altura  = 42.f;
    const float espaco  = 8.f;

    float x = inicioX + indice * (largura + espaco);
    return sf::FloatRect({x, topoY}, {largura, altura});
}

void Interface::desenharCardsHUD(sf::RenderWindow& janela, const std::vector<std::string>& disponiveis, const std::string& selecionado, int saldo) {
    auto imagemDoDefensor = [](const std::string& id) -> std::string {
        if (id == "estudante")  return "aluno.png";
        if (id == "professor")  return "Professor.png";
        if (id == "monitor")    return "Monitor.png";
        if (id == "cozinheiro") return "cozinheiro.png";
        return "";
    };

    int total = std::min(4, static_cast<int>(disponiveis.size()));
    for (int i = 0; i < total; ++i) {
        const std::string& id = disponiveis[i];
        sf::FloatRect rect = areaCard(i);

        sf::RectangleShape card(rect.size);
        card.setPosition(rect.position);
        card.setFillColor(sf::Color(0, 0, 0, 165));

        if (id == selecionado) {
            card.setOutlineColor(sf::Color(255, 220, 60));
            card.setOutlineThickness(2.f);
        } else {
            card.setOutlineColor(sf::Color(255, 255, 255, 70));
            card.setOutlineThickness(1.f);
        }
        janela.draw(card);

        sf::Text tecla(m_fonte, "[" + std::to_string(i + 1) + "]", 12);
        tecla.setFillColor(sf::Color(220, 220, 220));
        tecla.setPosition({rect.position.x + 4.f, rect.position.y + 2.f});
        janela.draw(tecla);

        // Sprite deslocado para nao bater no numero nem sair por cima
        std::string arquivo = imagemDoDefensor(id);
        if (!arquivo.empty()) {
            desenharImagem(janela, arquivo, rect.position.x + 38.f, rect.position.y + 25.f);
        }

                // Custo do defensor
        const int custo = custoDoDefensor(id);
        if (custo >= 0) {
            const bool semSaldo = custo > saldo;

            // Escurece o card se o jogador não tem fichas suficientes (opcional)
            if (semSaldo) {
                sf::RectangleShape escuro(rect.size);
                escuro.setPosition(rect.position);
                escuro.setFillColor(sf::Color(0, 0, 0, 140));
                janela.draw(escuro);
            }

            sf::Text txtCusto(m_fonte, std::to_string(custo), 14);
            txtCusto.setFillColor(semSaldo ? sf::Color(255, 90, 90) : sf::Color(255, 225, 90));
            txtCusto.setOutlineColor(sf::Color::Black);
            txtCusto.setOutlineThickness(1.5f);
            txtCusto.setPosition({rect.position.x + 4.f, rect.position.y + 22.f});
            janela.draw(txtCusto);
        }
    }
}

int Interface::custoDoDefensor(const std::string& id) {
    auto it = m_custos.find(id);
    if (it != m_custos.end()) return it->second;

    int custo = -1;
    try {
        Defensor* d = FabricaDeEntidades::criar_defensor(id); // so para ler o custo
        custo = d->get_custo();
        delete d;
    } catch (const std::exception&) {
        // id desconhecido: o card fica sem custo
    }
    m_custos[id] = custo;
    return custo;
}

bool Interface::selecionarCardHUD(sf::Vector2f pos, const std::vector<std::string>& disponiveis, std::string& selecionado) const {
    int total = std::min(4, static_cast<int>(disponiveis.size()));
    for (int i = 0; i < total; ++i) {
        if (areaCard(i).contains(pos)) {
            selecionado = disponiveis[i];
            std::cout << "[HUD] selecionado: " << selecionado << "\n";
            return true;
        }
    }
    return false;
}

sf::FloatRect Interface::areaBotaoJogar() const {
    return sf::FloatRect({300.f, 280.f}, {200.f, 56.f});
}

sf::FloatRect Interface::areaBotaoSair() const {
    return sf::FloatRect({300.f, 360.f}, {200.f, 56.f});
}

bool Interface::cliqueJogar(sf::Vector2f pos) const {
    return areaBotaoJogar().contains(pos);
}

bool Interface::cliqueSair(sf::Vector2f pos) const {
    return areaBotaoSair().contains(pos);
}

void Interface::desenharBotao(sf::RenderWindow& janela, sf::FloatRect area,
                              const std::string& texto, bool destacado) {
    sf::RectangleShape fundo(area.size);
    fundo.setPosition(area.position);
    fundo.setFillColor(destacado ? sf::Color(60, 60, 20, 220) : sf::Color(0, 0, 0, 180));
    fundo.setOutlineColor(destacado ? sf::Color(255, 220, 60) : sf::Color(255, 255, 255, 120));
    fundo.setOutlineThickness(2.f);
    janela.draw(fundo);

    sf::Text t(m_fonte, texto, 26);
    t.setFillColor(destacado ? sf::Color(255, 220, 60) : sf::Color::White);
    // Centraliza o texto no meio do botão
    sf::FloatRect b = t.getLocalBounds();
    t.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
    t.setPosition({area.position.x + area.size.x / 2.f,
                   area.position.y + area.size.y / 2.f});
    janela.draw(t);
}

void Interface::desenharMenu(sf::RenderWindow& janela, sf::Vector2f mouse) {
    // Camada escura por cima do mapa, para o texto ficar legível
    sf::RectangleShape escuro({800.f, 600.f});
    escuro.setFillColor(sf::Color(0, 0, 0, 150));
    janela.draw(escuro);

    // Título
    sf::Text titulo(m_fonte, "Tower Defense UFV", 56);
    titulo.setFillColor(sf::Color(255, 225, 90));
    titulo.setOutlineColor(sf::Color::Black);
    titulo.setOutlineThickness(3.f);
    sf::FloatRect bt = titulo.getLocalBounds();
    titulo.setOrigin({bt.position.x + bt.size.x / 2.f, bt.position.y + bt.size.y / 2.f});
    titulo.setPosition({400.f, 170.f});
    janela.draw(titulo);

    // Subtítulo
    sf::Text sub(m_fonte, "Defenda o campus!", 22);
    sub.setFillColor(sf::Color::White);
    sub.setOutlineColor(sf::Color::Black);
    sub.setOutlineThickness(2.f);
    sf::FloatRect bs = sub.getLocalBounds();
    sub.setOrigin({bs.position.x + bs.size.x / 2.f, bs.position.y + bs.size.y / 2.f});
    sub.setPosition({400.f, 225.f});
    janela.draw(sub);

    // Botões (ficam amarelos quando o mouse está em cima)
    desenharBotao(janela, areaBotaoJogar(), "Jogar", areaBotaoJogar().contains(mouse));
    desenharBotao(janela, areaBotaoSair(),  "Sair",  areaBotaoSair().contains(mouse));
}

sf::FloatRect Interface::areaBotaoContinuar() const {
    return sf::FloatRect({280.f, 250.f}, {240.f, 56.f});
}

sf::FloatRect Interface::areaBotaoReiniciar() const {
    return sf::FloatRect({280.f, 320.f}, {240.f, 56.f});
}

sf::FloatRect Interface::areaBotaoMenuPrincipal() const {
    return sf::FloatRect({280.f, 390.f}, {240.f, 56.f});
}

bool Interface::cliqueContinuar(sf::Vector2f pos) const {
    return areaBotaoContinuar().contains(pos);
}

bool Interface::cliqueReiniciar(sf::Vector2f pos) const {
    return areaBotaoReiniciar().contains(pos);
}

bool Interface::cliqueMenuPrincipal(sf::Vector2f pos) const {
    return areaBotaoMenuPrincipal().contains(pos);
}

void Interface::desenharPause(sf::RenderWindow& janela, sf::Vector2f mouse) {
    // Camada escura por cima do jogo congelado
    sf::RectangleShape escuro({800.f, 600.f});
    escuro.setFillColor(sf::Color(0, 0, 0, 160));
    janela.draw(escuro);

    // Título
    sf::Text titulo(m_fonte, "Pausado", 52);
    titulo.setFillColor(sf::Color(255, 225, 90));
    titulo.setOutlineColor(sf::Color::Black);
    titulo.setOutlineThickness(3.f);
    sf::FloatRect bt = titulo.getLocalBounds();
    titulo.setOrigin({bt.position.x + bt.size.x / 2.f, bt.position.y + bt.size.y / 2.f});
    titulo.setPosition({400.f, 180.f});
    janela.draw(titulo);

    desenharBotao(janela, areaBotaoContinuar(),     "Continuar",      areaBotaoContinuar().contains(mouse));
    desenharBotao(janela, areaBotaoReiniciar(),     "Reiniciar",      areaBotaoReiniciar().contains(mouse));
    desenharBotao(janela, areaBotaoMenuPrincipal(), "Menu principal", areaBotaoMenuPrincipal().contains(mouse));
}