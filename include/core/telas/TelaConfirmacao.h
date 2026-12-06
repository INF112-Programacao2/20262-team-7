#ifndef TELACONFIRMACAO
#define TELACONFIRMACAO
#include "Tela.h"

// Confirmação (Sim/Não) antes de reiniciar ou sair da partida
class TelaConfirmacao : public Tela {
    public:
        TelaConfirmacao(GerenciadorDeTelas& gerenciador, Interface& interface);

        void desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) override;
        void tratarClique(sf::Vector2f pos) override;
        void tratarTecla(sf::Keyboard::Key tecla) override;
        void tratarMouseMovido(sf::Vector2f pos) override;
        void aoSair() override { m_destacado = 1; } // o padrão é sempre "Não"
        bool desenhaJogoAoFundo() const override { return true; } // mostra o jogo congelado por trás

    private:
        Botao m_sim;
        Botao m_nao;
        int m_destacado = 1; // 0 = Sim, 1 = Não (destacado de início, para ninguém reiniciar sem querer)
};

#endif