#ifndef MAPA_H
#define MAPA_H

#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include "ImagemNaoEncontradaException.h"

class Mapa {
public:
    // Dimensoes do mapa
    static constexpr int COLUNAS = 20;
    static constexpr int LINHAS = 15;

    // Zonas do mapa
    static constexpr int LINHAS_HUD = 2;          // 2 linhas = 80px no topo (Cards/HUD)
    static constexpr int LINHA_INICIO_LAGO = 11;  // Linhas 12, 13 e 14 = 120px em baixo (Lago)
    static constexpr int COLUNA_INICIO_JOGO = 3;  // Colunas 0, 1 e 2 = 120px à esquerda
    static constexpr int COLUNA_FIM_JOGO = 17;    // Colunas 17, 18 e 19 = 120px à direita

    // Tamanho da area jogavel (e do Tabuleiro da logica)
    static constexpr int LINHAS_JOGO  = LINHA_INICIO_LAGO - LINHAS_HUD;       // 9
    static constexpr int COLUNAS_JOGO = COLUNA_FIM_JOGO - COLUNA_INICIO_JOGO; // 14

    static constexpr float TAMANHO_TILE = 40.0f;
    static constexpr float MARGEM = 1.0f;

    static constexpr float LARGURA_JOGO = COLUNAS * TAMANHO_TILE; // 800
    static constexpr float ALTURA_JOGO  = LINHAS * TAMANHO_TILE;  // 600

    static inline const std::string DIR_IMAGENS = "assets/imagens/"; 

    Mapa();
    void desenhar(sf::RenderWindow& janela);
    void desenharMalhaDebug(sf::RenderWindow& janela);
    int getTipoCelula(int linha, int coluna) const;

private:

    int m_grid[LINHAS][COLUNAS];

    sf::Texture m_texturaFundo;
    sf::Sprite m_spriteFundo;
};

#endif