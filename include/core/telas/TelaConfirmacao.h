#ifndef TELACONFIRMACAO
#define TELACONFIRMACAO
#include "Tela.h"

// Tela de confirmação (Sim/Não) para reiniciar a partida ou sair para a tela inicial
class TelaConfirmacao : public Tela {
    public:
        TelaConfirmacao(GerenciadorDeTelas& gerenciador, Interface& interface);

        void desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) override;
        void tratarClique(sf::Vector2f pos) override;
        void tratarTecla(sf::Keyboard::Key tecla) override;
        bool desenhaJogoAoFundo() const override { return true; } // mostra o jogo congelado por trás

    private:
        Botao m_sim;
        Botao m_nao;
};

#endif