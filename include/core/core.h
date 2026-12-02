#ifndef APLICACAO_HPP
#define APLICACAO_HPP

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <iostream>
#include "mapa.h"
#include "interface.h"

class Tabuleiro; // da logica do jogo

class Aplicacao {
public:
    // mostrarPersonagens = false -> so o mapa (teste 1)
    // mostrarPersonagens = true  -> mapa + personagens parados (teste 2)
    explicit Aplicacao(bool mostrarPersonagens = false);
    void rodar(); // executa o loop principal do jogo
    void setTabuleiro(const Tabuleiro* tabuleiro) { m_tabuleiro = tabuleiro; }

private:
    void processarEventos(); // trata as entradas
    void atualizar(float dt); // atualiza o estado do jogo com base no tempo
    void desenhar(); // renderiza os elementos gráficos na tela
    
    sf::RenderWindow m_janela;
    sf::Clock m_relogio;
    Mapa m_mapa; // Instância do mapa do jogo
    Interface m_interface; // Personagens parados desenhados sobre o mapa
    bool m_mostrarPersonagens;
    const Tabuleiro* m_tabuleiro = nullptr;
};

#endif