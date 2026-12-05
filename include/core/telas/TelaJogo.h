#ifndef TELAJOGO
#define TELAJOGO
#include "Tela.h"
#include <string>

// Tela do jogo (desenha o tabuleiro, os personagens, o HUD e trata os cliques)
class TelaJogo : public Tela {
    public:
        TelaJogo(GerenciadorDeTelas& gerenciador, Interface& interface) : Tela(gerenciador, interface) {}

        void atualizar(float dt) override;
        void desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) override;
        void tratarClique(sf::Vector2f pos) override;
        void tratarTecla(sf::Keyboard::Key tecla) override;
        void tratarCliqueDireito() override;
        void tratarSoltar(sf::Vector2f pos) override;
        void tratarMouseMovido(sf::Vector2f pos) override { m_posMouse = pos; }

        void aoSair() override { m_arrastando = false; } // cancela o arrasto se sair da tela
        void resetar() override { m_selecionado.clear(); m_arrastando = false; m_ultimaOnda = 0; m_tempoAvisoOnda = 0.f; m_acumulador = 0.0f; }

    private:
        static constexpr float PASSO_DE_TEMPO = 0.1f; // mesmo valor do passo da Partida (1 ciclo = 0,1 s)
        float m_acumulador = 0.0f; // acumula o tempo para atualizar a Partida a cada PASSO_DE_TEMPO

        std::string m_selecionado; // "estudante", "professor"... (vazio = nenhum)

        bool m_arrastando = false; // true se o jogador está arrastando um card do HUD
        sf::Vector2f m_posMouse{0.f, 0.f}; // posição do mouse (em coordenadas do jogo, 800x600)

        void selecionarPorTecla(sf::Keyboard::Key tecla); // seleciona o card correspondente à tecla (1, 2, 3 ou 4)
        bool celulaEm(sf::Vector2f pos, int& linha, int& coluna) const; // false se fora do tabuleiro
        bool podePosicionar(int linha, int coluna); // célula livre e saldo suficiente?
        bool posicionarSelecionado(sf::Vector2f pos); // true se posicionou o defensor

        // Aviso "Onda N chegando!"
        static constexpr float DURACAO_AVISO_ONDA = 2.0f;  // segundos
        int m_ultimaOnda = 0;          // 0 = ainda não viu nenhuma
        float m_tempoAvisoOnda = 0.f;  // quanto falta para o aviso sumir
        
};

#endif