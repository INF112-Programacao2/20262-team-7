#ifndef APLICACAO_HPP
#define APLICACAO_HPP

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <iostream>
#include "mapa.h"
#include "interface.h"
#include "telas/GerenciadorDeTelas.h"

class Partida; // controla a partida (tabuleiro, economia, ondas...)

class Aplicacao {
public:
    // mostrarPersonagens = false -> so o mapa (teste 1)
    // mostrarPersonagens = true  -> mapa + personagens parados (teste 2)
    explicit Aplicacao(bool mostrarPersonagens = false);
    void rodar(); // executa o loop principal do jogo

    void setPartida(Partida* partida) { m_partida = partida; }
    Partida* getPartida() const { return m_partida; }
    void fechar() { m_janela.close(); }

private:
    void processarEventos(); // repassa as entradas para o gerenciador
    void atualizar(float dt);
    void desenhar();

    sf::RenderWindow m_janela;
    sf::Clock m_relogio;
    Mapa m_mapa;
    Interface m_interface;
    bool m_mostrarPersonagens;

    Partida* m_partida = nullptr;

    // Declarado depois da m_interface, que as telas usam
    GerenciadorDeTelas m_gerenciador;
};

#endif