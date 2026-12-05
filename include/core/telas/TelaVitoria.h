#ifndef TELAVITORIA
#define TELAVITORIA
#include "Tela.h"

// Tela de vitória do jogo (botão de voltar ao menu principal)
class TelaVitoria : public Tela {
    public:
        TelaVitoria(GerenciadorDeTelas& gerenciador, Interface& interface);

        void desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) override;
        void tratarClique(sf::Vector2f pos) override;
        bool desenhaJogoAoFundo() const override {return true;} // desenha o jogo por trás da tela de vitoria

    private:
        Botao m_jogarDeNovo;
        Botao m_menu;
};

#endif