#ifndef INTERFACE_H
#define INTERFACE_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cstdint>

#include "mapa.h"
#include "ImagemNaoEncontradaException.h"

#include "core/hud/EstiloHud.h"
#include "core/hud/HudStatus.h"
#include "core/hud/HudCards.h"
#include "core/hud/HudBotoes.h"

class Tabuleiro; // da logica do jogo (src/Tabuleiro.h)

// Desenha as imagens do jogo sobre o mapa
class Interface
{
public:
    Interface();

    // Teste 2: personagens parados em posicoes fixas
    void desenhar(sf::RenderWindow &janela);

    // Teste 3: desenha defensores, inimigos e projeteis do Tabuleiro
    void desenharTabuleiro(sf::RenderWindow &janela, const Tabuleiro &tabuleiro);

    static inline const std::string DIR_FONTES = "assets/fontes/";

    // Arrastar e soltar: desenha o defensor "preso" ao mouse (pos, em coordenadas do jogo) e pinta a
    // célula de destino: verde se dá para posicionar ('pode'), vermelha se não.
    void desenharArrasto(sf::RenderWindow &janela, const std::string &id, sf::Vector2f pos,
                         bool temCelula, int linha, int coluna, bool pode);

    // Ferramentas de desenho usadas pelas telas
    void desenharBotao(sf::RenderWindow &janela, sf::FloatRect area, const std::string &texto, bool destacado);
    void desenharTextoCentralizado(sf::RenderWindow &janela, const std::string &texto, unsigned tamanho,
                                   sf::Vector2f centro, sf::Color cor, float contorno = 3.f);
    void desenharCamadaEscura(sf::RenderWindow &janela, std::uint8_t opacidade);

    // Aviso grande no meio da tela
    void desenharAvisoOnda(sf::RenderWindow &janela, const std::string &texto);

    // HUD (cada parte cuida do próprio desenho e da própria entrada)
    HudStatus &status() { return m_status; }
    HudCards &cards() { return m_cards; }
    HudBotoes &botoes() { return m_botoes; }

private:
    struct Personagem
    {
        std::string imagem; // arquivo em assets/imagens/
        int linha, coluna;  // celula do mapa onde fica
    };

    // Carrega a textura na primeira vez; lanca ImagemNaoEncontradaException se falhar
    const sf::Texture &textura(const std::string &arquivo);

    // Desenha a imagem centralizada no ponto (x, y), em pixels, ajustada ao tamanho de um tile
    void desenharImagem(sf::RenderWindow &janela, const std::string &arquivo, float x, float y,
                        float tamanho = Mapa::TAMANHO_TILE, std::uint8_t opacidade = 255,
                        sf::Color cor = sf::Color::White);


    // A ORDEM IMPORTA: m_estilo vem antes dos HUDs, que guardam referência a ele,
    // e o construtor deve inicializá-los nessa mesma ordem.
    EstiloHud m_estilo;
    HudStatus m_status;
    HudCards m_cards;
    HudBotoes m_botoes;

    std::vector<Personagem> m_personagens;

    sf::Font m_fonte;
    sf::Font m_fonteNumeros;

    void desenharDanos(sf::RenderWindow &janela, const Tabuleiro &tabuleiro);
    void desenharNumeroDeDano(sf::RenderWindow &janela, float x, float y, int dano, float prog, sf::Color cor);
};

#endif