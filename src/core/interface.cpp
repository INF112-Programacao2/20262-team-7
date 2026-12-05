#include "core/interface.h"
#include <algorithm>
#include <exception>
#include <iostream>
#include <cmath>
#include <stdexcept>

#include "Tabuleiro.h"
#include "Entidade.h"
#include "Defensor.h"
#include "Inimigo.h"
#include "Projetil.h"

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

    // true: barra de vida sempre aparece. false: so quando o defensor esta machucado.
    const bool VIDA_SEMPRE_VISIVEL = true;

    // Barra de vida centrada em x, com o topo em y: verde, amarela ou vermelha conforme a vida
    void desenharBarraDeVida(sf::RenderWindow &janela, float x, float y, int vida, int vidaMax,
                             float larguraBarra = 30.0f, float alturaBarra = 6.0f)
    {
        if (vidaMax <= 0)
            return;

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

    // Quantos passos (10 passos = 1 s) dura o efeito de dano (flash vermelho + numero)
    const int DURACAO_GOLPE = 4;

    // Pixels que o inimigo "avanca" sobre o defensor logo depois de bater: 8, 5, 2 e volta ao lugar
    float investidaDoInimigo(Inimigo &inimigo)
    {
        if (!inimigo.esta_atacando() || inimigo.get_ataques_realizados() == 0)
            return 0.0f;

        const int passos = inimigo.get_passos_desde_ataque();
        return passos < 3 ? 8.0f - passos * 3.0f : 0.0f;
    }

    // 0 = normal, 1 = vermelho total (acabou de levar dano). Vale para defensor e inimigo.
    float intensidadeDoDano(const Entidade &entidade)
    {
        return std::max(0.0f, 1.0f - entidade.get_passos_desde_dano() / static_cast<float>(DURACAO_GOLPE));
    }
}

Interface::Interface()
    : m_estilo(Mapa::DIR_IMAGENS, DIR_FONTES),
      m_status(m_estilo),
      m_cards(m_estilo),
      m_botoes(m_estilo)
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
    return m_estilo.textura(arquivo);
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
    const std::string arquivo = HudCards::imagemDoDefensor(id);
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
    for (int l = 0; l < tabuleiro.get_linhas(); l++)
    {
        // Defensores: um por celula (ficam vermelhos quando acabam de levar dano)
        for (int c = 0; c < tabuleiro.get_colunas(); c++)
        {
            Defensor *d = tabuleiro.get_defensor(l, c);
            if (d)
            {
                const auto tom = static_cast<std::uint8_t>(255 - 190 * intensidadeDoDano(*d)); // 255 normal -> 65 bem vermelho
                desenharImagem(janela, IMAGEM_DO_PERSONAGEM.at(d->get_nome()),
                               pixelX(c), pixelY(l), Mapa::TAMANHO_TILE, 255,
                               sf::Color(255, tom, tom));
            }
        }

        // Inimigos: a coluna e double (eles andam aos poucos); ao bater, avancam sobre o defensor
        for (Inimigo *i : tabuleiro.get_inimigos_na_linha(l))
        {
            const auto tom = static_cast<std::uint8_t>(255 - 190 * intensidadeDoDano(*i)); // 255 normal -> 65 bem vermelho
            desenharImagem(janela, IMAGEM_DO_PERSONAGEM.at(i->get_nome()),
                           pixelX(i->get_coluna()) - investidaDoInimigo(*i), pixelY(l),
                           Mapa::TAMANHO_TILE, 255, sf::Color(255, tom, tom));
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

    // Barras de vida dos inimigos: acima da cabeca, so depois que levam dano
    // (chefes mostram sempre e maior). Desenhadas depois de todos os sprites para nao serem tampadas.
    for (int l = 0; l < tabuleiro.get_linhas(); l++)
    {
        for (Inimigo *i : tabuleiro.get_inimigos_na_linha(l))
        {
            const bool chefe = i->eh_chefe();
            if (!chefe && i->get_vida() >= i->get_vida_maxima())
                continue;

            const float x = std::round(pixelX(i->get_coluna()));
            const float y = std::round(pixelY(l)) - Mapa::TAMANHO_TILE / 2.0f; // topo do tile
            desenharBarraDeVida(janela, x, y, i->get_vida(), i->get_vida_maxima(),
                                chefe ? 40.0f : 24.0f, chefe ? 6.0f : 4.0f);
        }
    }

    // Numero de dano sobre quem acabou de levar dano (defensor ou inimigo)
    desenharDanos(janela, tabuleiro);
}

// Numero "-N" subindo e sumindo sobre a celula (x, y = centro dela). prog vai de 0 a 1.
void Interface::desenharNumeroDeDano(sf::RenderWindow &janela, float x, float y, int dano, float prog, sf::Color cor)
{
    const std::uint8_t opacidade = static_cast<std::uint8_t>(255 * (1.0f - prog * prog));

    sf::Text numero(m_fonteNumeros, "-" + std::to_string(dano), 16);
    numero.setFillColor(sf::Color(cor.r, cor.g, cor.b, opacidade));
    numero.setOutlineColor(sf::Color(0, 0, 0, opacidade));
    numero.setOutlineThickness(2.0f);

    const sf::FloatRect caixa = numero.getLocalBounds();
    numero.setOrigin({caixa.position.x + caixa.size.x / 2.0f, caixa.position.y + caixa.size.y / 2.0f});
    numero.setPosition({std::round(x), std::round(y - 22.0f - prog * 14.0f)});
    janela.draw(numero);
}

// Numeros de dano sobre defensores e inimigos que acabaram de perder vida
void Interface::desenharDanos(sf::RenderWindow &janela, const Tabuleiro &tabuleiro)
{
    const sf::Color cor(255, 80, 80);

    for (int l = 0; l < tabuleiro.get_linhas(); l++)
    {
        for (int c = 0; c < tabuleiro.get_colunas(); c++)
        {
            Defensor *d = tabuleiro.get_defensor(l, c);
            if (d && d->get_passos_desde_dano() < DURACAO_GOLPE && d->get_ultimo_dano() > 0)
            {
                const float prog = (d->get_passos_desde_dano() + 1) / static_cast<float>(DURACAO_GOLPE);
                desenharNumeroDeDano(janela, pixelX(c), pixelY(l), d->get_ultimo_dano(), prog, cor);
            }
        }

        for (Inimigo *i : tabuleiro.get_inimigos_na_linha(l))
        {
            if (i->get_passos_desde_dano() < DURACAO_GOLPE && i->get_ultimo_dano() > 0)
            {
                const float prog = (i->get_passos_desde_dano() + 1) / static_cast<float>(DURACAO_GOLPE);
                desenharNumeroDeDano(janela, pixelX(i->get_coluna()), pixelY(l), i->get_ultimo_dano(), prog, cor);
            }
        }
    }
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

void Interface::desenharAvisoOnda(sf::RenderWindow &janela, const std::string &texto)
{
    sf::RectangleShape faixa({Mapa::LARGURA_JOGO, 70.f});
    faixa.setPosition({0.f, 265.f});
    faixa.setFillColor(sf::Color(0, 0, 0, 140));
    janela.draw(faixa);

    desenharTextoCentralizado(janela, texto, 40, {Mapa::LARGURA_JOGO / 2.f, Mapa::ALTURA_JOGO / 2.f}, sf::Color(255, 225, 90), 3.f);
}