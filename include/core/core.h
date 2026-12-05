#ifndef APLICACAO_HPP
#define APLICACAO_HPP

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <iostream>
#include "mapa.h"
#include "interface.h"
#include "telas/Estado.h"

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
    void processarEventos(); // trata as entradas
    void atualizar(float dt); // atualiza o estado do jogo com base no tempo
    void desenhar(); // renderiza os elementos gráficos na tela
    void mudarEstado(Estado novo);   // troca de tela e avisa a Partida
    void tratarTecla(sf::Keyboard::Key tecla);

    Estado m_estado = Estado::Menu;  // o jogo sempre começa no menu
    
    sf::RenderWindow m_janela;
    sf::Clock m_relogio;
    Mapa m_mapa; // Instância do mapa do jogo
    Interface m_interface; // Personagens parados desenhados sobre o mapa
    bool m_mostrarPersonagens;

    // --- Partida ---
    Partida* m_partida = nullptr;

    // Mesmo valor do passo da Partida (1 ciclo = 0,1 s)
    static constexpr float PASSO_DE_TEMPO = 0.1f;
    float m_acumulador = 0.0f;
    
    void tratarClique(sf::Vector2f pos);   // pos em coordenadas do mapa (800x600)

    void selecionarPorTecla(sf::Keyboard::Key tecla);
    std::string m_selecionado;   // "estudante", "professor"... (vazio = nenhum)

    // Arrastar e soltar um card do HUD até o mapa 
    bool m_arrastando = false;
    sf::Vector2f m_posMouse{0.f, 0.f};                 // em coordenadas do jogo (800x600)
    void soltarArrasto(sf::Vector2f pos);              // solta o card: posiciona se der
    bool celulaEm(sf::Vector2f pos, int& linha, int& coluna) const;  // false se fora do tabuleiro
    bool podePosicionar(int linha, int coluna);        // célula livre e saldo suficiente?
    bool posicionarSelecionado(sf::Vector2f pos);      // true se posicionou o defensor
};

#endif