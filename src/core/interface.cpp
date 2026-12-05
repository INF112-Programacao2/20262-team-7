#include "core/interface.h"
#include <algorithm>
#include <exception>
#include <iostream>
#include <cmath>
#include <stdexcept>

#include "Tabuleiro.h"
#include "FabricaDeEntidades.h"
#include "Defensor.h"
#include "Inimigo.h"
#include "Projetil.h"
#include "ControlarPartida/Partida.h"
#include "ControlarPartida/Economia.h"
#include "ControlarPartida/Nucleo.h"

namespace
{
    // get_nome() de cada personagem -> arquivo em assets/imagens/
    const std::map<std::string, std::string> IMAGEM_DO_PERSONAGEM = {
        {"Estudante de Informática", "aluno.png"},
        {"Professor de Cálculo", "Professor.png"},
        {"Monitor da Turma", "Monitor.png"},
        {"Cozinheiro do RU", "cozinheiro.png"},
        {"Prova Surpresa", "prova_surpresa.png"},
        {"Prazo de Entrega", "prazo_de_entrega.png"},
        {"Reprovação", "reprovacao.png"},
    };

    // Celula do Tabuleiro (linha, coluna) -> centro dela na janela, em pixels
    float pixelX(double coluna)
    {
        return (Mapa::COLUNA_INICIO_JOGO + static_cast<float>(coluna) + 0.5f) * Mapa::TAMANHO_TILE;
    }
    float pixelY(int linha)
    {
        return (Mapa::LINHAS_HUD + linha + 0.5f) * Mapa::TAMANHO_TILE;
    }

    // id do defensor (como a Fase os chama) -> arquivo em assets/imagens/
    std::string imagemDoDefensor(const std::string &id)
    {
        if (id == "estudante")
            return "aluno.png";
        if (id == "professor")
            return "Professor.png";
        if (id == "monitor")
            return "Monitor.png";
        if (id == "cozinheiro")
            return "cozinheiro.png";
        return "";
    }

    // Tamanho de fonte múltiplo de 8 mais próximo de 'px'
    unsigned fonteMultiploDe8(float px)
    {
        return 8u * static_cast<unsigned>(std::max(1L, std::lround(px / 8.f)));
    }

    // Escreve 'texto' com a borda esquerda em x e centralizado na vertical em yCentro.
    // Devolve a largura ocupada.
    float escreverNumero(sf::RenderWindow &janela, const sf::Font &fonte, const std::string &texto,
                         unsigned tamanho, float x, float yCentro, sf::Color cor, float contorno = 2.f)
    {
        sf::Text t(fonte, texto, tamanho);
        t.setFillColor(cor);
        t.setOutlineColor(sf::Color::Black);
        t.setOutlineThickness(contorno);

        sf::FloatRect caixa = t.getLocalBounds();
        t.setOrigin({caixa.position.x, caixa.position.y + caixa.size.y / 2.f});
        t.setPosition({x, yCentro});
        janela.draw(t);
        return caixa.size.x;
    }

    // true: barra de vida sempre aparece. false: so quando o defensor esta machucado.
    const bool VIDA_SEMPRE_VISIVEL = true;

    // Barra de vida centrada em x, com o topo em y: verde, amarela ou vermelha conforme a vida
    void desenharBarraDeVida(sf::RenderWindow &janela, float x, float y, int vida, int vidaMax)
    {
        if (vidaMax <= 0)
            return;

        const float larguraBarra = 30.0f;
        const float alturaBarra = 6.0f;
        const float razao = std::clamp(static_cast<float>(vida) / static_cast<float>(vidaMax), 0.0f, 1.0f);

        sf::RectangleShape fundo({larguraBarra, alturaBarra});
        fundo.setPosition({x - larguraBarra / 2.0f, y});
        fundo.setFillColor(sf::Color(0, 0, 0, 190));
        janela.draw(fundo);

        sf::Color cor = razao > 0.6f ? sf::Color(80, 220, 80) : razao > 0.3f ? sf::Color(255, 210, 60)
                                                                             : sf::Color(240, 70, 70);

        sf::RectangleShape cheia({std::round((larguraBarra - 2.0f) * razao), alturaBarra - 2.0f});
        cheia.setPosition({x - larguraBarra / 2.0f + 1.0f, y + 1.0f});
        cheia.setFillColor(cor);
        janela.draw(cheia);
    }

    // Quantos passos (10 passos = 1 s) dura o efeito de um golpe de inimigo
    const int DURACAO_GOLPE = 4;

    // Pixels que o inimigo "avanca" sobre o defensor logo depois de bater: 8, 5, 2 e volta ao lugar
    float investidaDoInimigo(Inimigo &inimigo)
    {
        if (!inimigo.esta_atacando() || inimigo.get_ataques_realizados() == 0)
            return 0.0f;

        const int passos = inimigo.get_passos_desde_ataque();
        return passos < 3 ? 8.0f - passos * 3.0f : 0.0f;
    }

        // Um golpe de inimigo acontecendo agora
    struct GolpeAtivo {
        int linha, coluna; // celula do defensor atingido
        int passos;        // 0 = acabou de bater
        int dano;
    };

    std::vector<GolpeAtivo> golpesAtivos(const Tabuleiro &tabuleiro)
    {
        std::vector<GolpeAtivo> golpes;
        for (int l = 0; l < tabuleiro.get_linhas(); l++)
        {
            for (Inimigo *i : tabuleiro.get_inimigos_na_linha(l))
            {
                if (!i->esta_atacando() || i->get_ataques_realizados() == 0) continue;

                const int passos = i->get_passos_desde_ataque();
                if (passos >= DURACAO_GOLPE) continue;

                // O inimigo para encostado no defensor: o alvo esta na celula logo a frente dele
                const int coluna = static_cast<int>(std::lround(i->get_coluna())) - 1;
                if (coluna < 0 || coluna >= tabuleiro.get_colunas()) continue;

                golpes.push_back({l, coluna, passos, i->get_dano()});
            }
        }
        return golpes;
    }

    // 0 = defensor normal, 1 = vermelho total
    float intensidadeDoGolpe(const std::vector<GolpeAtivo> &golpes, int linha, int coluna)
    {
        float f = 0.0f;
        for (const GolpeAtivo &g : golpes)
            if (g.linha == linha && g.coluna == coluna)
                f = std::max(f, 1.0f - g.passos / static_cast<float>(DURACAO_GOLPE));
        return f;
    }
}

Interface::Interface()
{
    // Defensores (linha 7)
    m_personagens.push_back({"aluno.png", 7, 6});
    m_personagens.push_back({"Professor.png", 7, 8});
    m_personagens.push_back({"Monitor.png", 7, 10});
    m_personagens.push_back({"cozinheiro.png", 7, 12});

    // Inimigos (linha 3)
    m_personagens.push_back({"prova_surpresa.png", 3, 7});
    m_personagens.push_back({"prazo_de_entrega.png", 3, 9});
    m_personagens.push_back({"reprovacao.png", 3, 11});

    // Nucleo (ultima linha jogavel, antes do lago)
    m_personagens.push_back({"nucleo.png", 10, 9});

    // Carrega as imagens uma unica vez (se alguma faltar, lanca excecao aqui)
    for (const Personagem &p : m_personagens)
    {
        textura(p.imagem);
    }

    textura("ficha.ru.png");
    textura("tiro.png");

    const std::string fonte = DIR_FONTES + "PixelifySans-Bold.ttf";
    if (!m_fonte.openFromFile(fonte))
    {
        throw ImagemNaoEncontradaException(fonte);
    }

    const std::string fonteNumeros = DIR_FONTES + "PressStart2P-Regular.ttf";
    if (!m_fonteNumeros.openFromFile(fonteNumeros))
    {
        throw ImagemNaoEncontradaException(fonteNumeros);
    }
    m_fonteNumeros.setSmooth(false);
}

const sf::Texture &Interface::textura(const std::string &arquivo)
{
    auto it = m_texturas.find(arquivo);
    if (it != m_texturas.end())
        return it->second;

    const std::string caminho = Mapa::DIR_IMAGENS + arquivo;
    sf::Texture tex;
    if (!tex.loadFromFile(caminho))
    {
        throw ImagemNaoEncontradaException(caminho);
    }
    tex.setSmooth(false); // pixel art
    std::cout << "[OK] " << arquivo << " carregada com sucesso!" << std::endl;
    return m_texturas.emplace(arquivo, std::move(tex)).first->second;
}

void Interface::desenharImagem(sf::RenderWindow &janela, const std::string &arquivo, float x, float y, float tamanho, std::uint8_t opacidade, sf::Color cor)
{
    const sf::Texture &tex = textura(arquivo);
    sf::Sprite sprite(tex);

    // Ajusta a imagem (32x32 ou 96x96) para caber em 'tamanho' x 'tamanho'
    sf::Vector2u t = tex.getSize();
    float escala = tamanho / static_cast<float>(std::max(t.x, t.y));
    sprite.setScale({escala, escala});

    // Centraliza no ponto
    sprite.setOrigin({t.x / 2.0f, t.y / 2.0f});
    sprite.setPosition({x, y});
    sprite.setColor(sf::Color(cor.r, cor.g, cor.b, opacidade));

    janela.draw(sprite);
}

void Interface::desenharArrasto(sf::RenderWindow &janela, const std::string &id, sf::Vector2f pos,
                                bool temCelula, int linha, int coluna, bool pode)
{
    // Célula de destino: verde se dá para posicionar, vermelha se não
    if (temCelula)
    {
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
    if (!arquivo.empty())
    {
        desenharImagem(janela, arquivo, pos.x, pos.y, Mapa::TAMANHO_TILE, 180);
    }
}

void Interface::desenhar(sf::RenderWindow &janela)
{
    for (const Personagem &p : m_personagens)
    {
        desenharImagem(janela, p.imagem, pixelX(p.coluna - Mapa::COLUNA_INICIO_JOGO + 0.0), pixelY(p.linha - Mapa::LINHAS_HUD));
    }
}

void Interface::desenharTabuleiro(sf::RenderWindow &janela, const Tabuleiro &tabuleiro)
{
    // Golpes de inimigos acontecendo agora (para o defensor atingido ficar vermelho)
    const std::vector<GolpeAtivo> golpes = golpesAtivos(tabuleiro);

    for (int l = 0; l < tabuleiro.get_linhas(); l++)
    {
        // Defensores: um por celula (ficam vermelhos quando acabam de apanhar)
        for (int c = 0; c < tabuleiro.get_colunas(); c++)
        {
            Defensor *d = tabuleiro.get_defensor(l, c);
            if (d)
            {
                const auto tom = static_cast<std::uint8_t>(255 - 190 * intensidadeDoGolpe(golpes, l, c)); // 255 normal -> 65 bem vermelho
                desenharImagem(janela, IMAGEM_DO_PERSONAGEM.at(d->get_nome()),
                               pixelX(c), pixelY(l), Mapa::TAMANHO_TILE, 255,
                               sf::Color(255, tom, tom));
            }
        }

        // Inimigos: a coluna e double (eles andam aos poucos); ao bater, avancam sobre o defensor
        for (Inimigo *i : tabuleiro.get_inimigos_na_linha(l))
        {
            desenharImagem(janela, IMAGEM_DO_PERSONAGEM.at(i->get_nome()), pixelX(i->get_coluna()) - investidaDoInimigo(*i), pixelY(l));
        }
    }

    // Projeteis: imagem do tiro (assets/imagens/tiro.png) com sombra no chao
    sf::CircleShape sombra(8.0f);
    sombra.setOrigin({8.0f, 8.0f});
    sombra.setScale({1.0f, 0.3f});
    sombra.setFillColor(sf::Color(0, 0, 0, 70));

    for (Projetil *p : tabuleiro.get_projeteis())
    {
        if (!p->esta_ativo())
            continue;

        // Posicao em pixels inteiros: a arte fica nitida, sem tremer
        float x = std::round(pixelX(p->get_coluna()));
        float y = std::round(pixelY(p->get_linha()));

        sombra.setPosition({x, y + 12.0f});
        janela.draw(sombra);

        desenharImagem(janela, "tiro.png", x, y - 4.0f, 48.0f); // sai na altura do peito
    }

    // Barras de vida dos defensores (por cima dos desenhos, no pe de cada celula)
    for (int l = 0; l < tabuleiro.get_linhas(); l++)
    {
        for (int c = 0; c < tabuleiro.get_colunas(); c++)
        {
            Defensor *d = tabuleiro.get_defensor(l, c);
            if (!d)
                continue;

            if (VIDA_SEMPRE_VISIVEL || d->get_vida() < d->get_vida_maxima())
            {
                desenharBarraDeVida(janela, std::round(pixelX(c)), std::round(pixelY(l)) + 14.0f,
                                    d->get_vida(), d->get_vida_maxima());
            }
        }
    }

    // Numero de dano quando um inimigo bate em um defensor
    desenharDanosDosInimigos(janela, tabuleiro);
}

void Interface::desenharDanosDosInimigos(sf::RenderWindow &janela, const Tabuleiro &tabuleiro)
{
    for (const GolpeAtivo &g : golpesAtivos(tabuleiro))
    {
        const float prog = (g.passos + 1) / static_cast<float>(DURACAO_GOLPE); // 0..1 durante o efeito
        const std::uint8_t opacidade = static_cast<std::uint8_t>(255 * (1.0f - prog * prog));

        const float x = std::round(pixelX(g.coluna));
        const float y = std::round(pixelY(g.linha));

        // Dano subindo e sumindo sobre o defensor
        sf::Text numero(m_fonteNumeros, "-" + std::to_string(g.dano), 16);
        numero.setFillColor(sf::Color(255, 80, 80, opacidade));
        numero.setOutlineColor(sf::Color(0, 0, 0, opacidade));
        numero.setOutlineThickness(2.0f);

        const sf::FloatRect caixa = numero.getLocalBounds();
        numero.setOrigin({caixa.position.x + caixa.size.x / 2.0f, caixa.position.y + caixa.size.y / 2.0f});
        numero.setPosition({x, std::round(y - 22.0f - prog * 14.0f)});
        janela.draw(numero);
    }
}

void Interface::desenharHUD(sf::RenderWindow &janela, Partida &partida)
{
    // O jogo é desenhado numa view de 800x600 esticada para a janela. O HUD usa os pixels reais
    // da janela: o texto não é esticado e fica nítido em qualquer tamanho de janela.
    const sf::View viewJogo = janela.getView();
    const float s = janela.getSize().x / viewJogo.getSize().x; // escala jogo -> janela (ex.: 1,5)
    janela.setView(janela.getDefaultView());

    const float hudY = 14.f * s;
    const float hudAltura = 52.f * s;
    const float centroY = hudY + hudAltura / 2.f;

    const float margem = 8.f * s;    // espaço interno da caixa
    const float tamIcone = 40.f * s; // ícone cabe dentro da caixa
    const float espaco = 8.f * s;    // entre o ícone e o número
    const unsigned tamTexto = fonteMultiploDe8(21.f * s);

    // Caixa que se ajusta ao texto: [ícone] [número]. Devolve a coordenada x do fim da caixa.
    auto desenharIndicador = [&](float x, const std::string &icone, const std::string &texto,
                                 sf::Color cor) -> float
    {
        sf::Text medida(m_fonteNumeros, texto, tamTexto);
        const float largura = margem + tamIcone + espaco + medida.getLocalBounds().size.x + margem;

        sf::RectangleShape fundo({largura, hudAltura});
        fundo.setPosition({x, hudY});
        fundo.setFillColor(sf::Color(0, 0, 0, 170));
        fundo.setOutlineColor(sf::Color(255, 255, 255, 90));
        fundo.setOutlineThickness(1.f);
        janela.draw(fundo);

        desenharImagem(janela, icone, x + margem + tamIcone / 2.f, centroY, tamIcone);
        escreverNumero(janela, m_fonteNumeros, texto, tamTexto,
                       x + margem + tamIcone + espaco, centroY, cor);
        return x + largura;
    };

    // 1. Saldo (Fichas do RU)
    float fim = desenharIndicador(10.f * s, "ficha.ru.png",
                                  std::to_string(partida.getEconomia().getSaldo()),
                                  sf::Color(255, 225, 90));

    // 2. Vida do Núcleo (fica vermelha quando está em perigo)
    const int vidaAtual = partida.getNucleo().getVidaAtual();
    const int vidaMax = partida.getNucleo().getVidaMaxima();
    sf::Color corVida = (vidaAtual <= vidaMax * 0.3f) ? sf::Color(255, 90, 90) : sf::Color::White;

    desenharIndicador(fim + 10.f * s, "nucleo.png",
                      std::to_string(vidaAtual) + "/" + std::to_string(vidaMax), corVida);

    janela.setView(viewJogo); // volta para a view do jogo
}

// Área do card em coordenadas do JOGO (800x600): é a que o clique do mouse usa
sf::FloatRect Interface::areaCard(int indice) const
{
    const float inicioX = 330.f; // Depois das caixas de saldo e vida, sem sobrepor
    const float topoY = 4.f;
    const float largura = 72.f;
    const float altura = 72.f; // desenho em cima, [ficha] custo embaixo
    const float espaco = 6.f;  // 4 cards terminam em x=636: não cobrem as pilastras (x>=681)

    float x = inicioX + indice * (largura + espaco);
    return sf::FloatRect({x, topoY}, {largura, altura});
}

void Interface::desenharCardsHUD(sf::RenderWindow &janela, const std::vector<std::string> &disponiveis, const std::string &selecionado, int saldo)
{
    auto imagemDoDefensor = [](const std::string &id) -> std::string
    {
        if (id == "estudante")
            return "aluno.png";
        if (id == "professor")
            return "Professor.png";
        if (id == "monitor")
            return "Monitor.png";
        if (id == "cozinheiro")
            return "cozinheiro.png";
        return "";
    };

    // Mesmo esquema do HUD: desenha nos pixels reais da janela
    const sf::View viewJogo = janela.getView();
    const float s = janela.getSize().x / viewJogo.getSize().x;
    janela.setView(janela.getDefaultView());

    const unsigned tamTecla = fonteMultiploDe8(11.f * s);
    const unsigned tamCusto = fonteMultiploDe8(16.f * s);
    const float tamFicha = 24.f * s;
    const float espacoFicha = 6.f * s;

    int total = std::min(4, static_cast<int>(disponiveis.size()));
    for (int i = 0; i < total; ++i)
    {
        const std::string &id = disponiveis[i];

        // areaCard está em coordenadas do jogo; aqui converte para pixels da janela
        const sf::FloatRect jogo = areaCard(i);
        const float x = jogo.position.x * s;
        const float y = jogo.position.y * s;
        const float w = jogo.size.x * s;
        const float h = jogo.size.y * s;

        sf::RectangleShape card({w, h});
        card.setPosition({x, y});
        card.setFillColor(sf::Color(0, 0, 0, 165));

        if (id == selecionado)
        {
            card.setOutlineColor(sf::Color(255, 220, 60));
            card.setOutlineThickness(3.f);
        }
        else
        {
            card.setOutlineColor(sf::Color(255, 255, 255, 70));
            card.setOutlineThickness(1.f);
        }
        janela.draw(card);

        // Número da tecla de atalho (canto superior esquerdo)
        escreverNumero(janela, m_fonteNumeros, std::to_string(i + 1), tamTecla,
                       x + 6.f * s, y + 14.f * s, sf::Color(230, 230, 230));

        // Desenho do defensor
        std::string arquivo = imagemDoDefensor(id);
        if (!arquivo.empty())
        {
            desenharImagem(janela, arquivo, x + w / 2.f + 10.f * s, y + 24.f * s, 40.f * s);
        }

        // Custo: [ficha] número, centralizado no pé do card
        const int custo = custoDoDefensor(id);
        if (custo >= 0)
        {
            const bool semSaldo = custo > saldo;

            // Escurece o desenho se o jogador não tem fichas suficientes
            if (semSaldo)
            {
                sf::RectangleShape escuro({w, h});
                escuro.setPosition({x, y});
                escuro.setFillColor(sf::Color(0, 0, 0, 140));
                janela.draw(escuro);
            }

            const std::string texto = std::to_string(custo);
            sf::Text medida(m_fonteNumeros, texto, tamCusto);
            const float larguraTotal = tamFicha + espacoFicha + medida.getLocalBounds().size.x;
            const float inicio = x + (w - larguraTotal) / 2.f;
            const float yLinha = y + h - 14.f * s;

            desenharImagem(janela, "ficha.ru.png", inicio + tamFicha / 2.f, yLinha, tamFicha);
            escreverNumero(janela, m_fonteNumeros, texto, tamCusto, inicio + tamFicha + espacoFicha, yLinha,
                           semSaldo ? sf::Color(255, 100, 100) : sf::Color(255, 225, 90));
        }
    }

    janela.setView(viewJogo); // volta para a view do jogo
}

int Interface::custoDoDefensor(const std::string &id)
{
    auto it = m_custos.find(id);
    if (it != m_custos.end())
        return it->second;

    int custo = -1;
    try
    {
        Defensor *d = FabricaDeEntidades::criar_defensor(id); // so para ler o custo
        custo = d->get_custo();
        delete d;
    }
    catch (const std::exception &)
    {
        // id desconhecido: o card fica sem custo
    }
    m_custos[id] = custo;
    return custo;
}

bool Interface::selecionarCardHUD(sf::Vector2f pos, const std::vector<std::string> &disponiveis, std::string &selecionado) const
{
    int total = std::min(4, static_cast<int>(disponiveis.size()));
    for (int i = 0; i < total; ++i)
    {
        if (areaCard(i).contains(pos))
        {
            selecionado = disponiveis[i];
            std::cout << "[HUD] selecionado: " << selecionado << "\n";
            return true;
        }
    }
    return false;
}

void Interface::desenharBotao(sf::RenderWindow &janela, sf::FloatRect area,
                              const std::string &texto, bool destacado)
{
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

void Interface::desenharTextoCentralizado(sf::RenderWindow &janela, const std::string &texto, unsigned tamanho,
                                          sf::Vector2f centro, sf::Color cor, float contorno)
{
    sf::Text t(m_fonte, texto, tamanho);
    t.setFillColor(cor);
    t.setOutlineColor(sf::Color::Black);
    t.setOutlineThickness(contorno);

    sf::FloatRect b = t.getLocalBounds();
    t.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
    t.setPosition(centro);
    janela.draw(t);
}

void Interface::desenharCamadaEscura(sf::RenderWindow &janela, std::uint8_t opacidade)
{
    sf::RectangleShape escuro({Mapa::LARGURA_JOGO, Mapa::ALTURA_JOGO});
    escuro.setFillColor(sf::Color(0, 0, 0, opacidade));
    janela.draw(escuro);
}

void Interface::desenharOnda(sf::RenderWindow& janela, int ondaAtual, int totalOndas) {
    const float largura = 110.f;                 // era 190
    const float x = Mapa::LARGURA_JOGO - largura - 10.f;      // encostada no canto direito, com 10px de folga

    sf::RectangleShape fundo({largura, 38.f});
    fundo.setPosition({x, 12.f});
    fundo.setFillColor(sf::Color(0, 0, 0, 160));
    fundo.setOutlineColor(sf::Color(255, 255, 255, 60));
    fundo.setOutlineThickness(1.f);
    janela.draw(fundo);

    desenharTextoCentralizado(janela,
                              "Onda " + std::to_string(ondaAtual) + "/" + std::to_string(totalOndas),
                              18, {x + largura / 2.f, 31.f}, sf::Color::White, 2.f);
}

void Interface::desenharAvisoOnda(sf::RenderWindow &janela, const std::string &texto)
{
    sf::RectangleShape faixa({Mapa::LARGURA_JOGO, 70.f});
    faixa.setPosition({0.f, 265.f});
    faixa.setFillColor(sf::Color(0, 0, 0, 140));
    janela.draw(faixa);

    desenharTextoCentralizado(janela, texto, 40, {Mapa::LARGURA_JOGO / 2.f, Mapa::ALTURA_JOGO / 2.f}, sf::Color(255, 225, 90), 3.f);
}