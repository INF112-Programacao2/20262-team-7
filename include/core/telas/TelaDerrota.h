#ifndef TELADERROTA
#define TELADERROTA
#include "Tela.h"

// Tela de derrota (Reprovado!): resumo da partida e botões Reiniciar e Sair
class TelaDerrota : public Tela {
    public:
        TelaDerrota(GerenciadorDeTelas& gerenciador, Interface& interface);

        void desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) override;
        void tratarClique(sf::Vector2f pos) override;
        void tratarTecla(sf::Keyboard::Key tecla) override;
        void tratarMouseMovido(sf::Vector2f pos) override;
        void aoSair() override { m_destacado = 0; } // ao reabrir, o destaque volta para "Reiniciar"
        bool desenhaJogoAoFundo() const override { return true; } // desenha o jogo por trás

    private:
        Botao m_reiniciar;
        Botao m_sair;
        int m_destacado = 0; // 0 = Reiniciar, 1 = Sair

        void executar(int indice);
};

#endif