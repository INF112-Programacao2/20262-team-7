#ifndef TELADERROTA
#define TELADERROTA
#include "Tela.h"

// Tela de derrota do jogo (botão de voltar ao menu principal)
class TelaDerrota : public Tela {
    public:
        TelaDerrota(GerenciadorDeTelas& gerenciador, Interface& interface);

        void desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) override;
        void tratarClique(sf::Vector2f pos) override;
        bool desenhaJogoAoFundo() const override {return true;} // desenha o jogo por trás da tela de derrota

    private:
        Botao m_jogarDeNovo;
        Botao m_menu;
};

#endif