#ifndef TELAINICIAL
#define TELAINICIAL
#include "Tela.h"

// Tela inicial do jogo (título e botões de jogar, como jogar e sair)
class TelaInicial : public Tela {
    public:
        TelaInicial(GerenciadorDeTelas& gerenciador, Interface& interface);

        void desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) override;
        void tratarClique(sf::Vector2f pos) override;
        void tratarMouseMovido(sf::Vector2f pos) override;
        void tratarTecla(sf::Keyboard::Key tecla) override;

    private:
        void acionar(int indice);

        Botao m_jogar;
        Botao m_comoJogar;
        Botao m_sair;
        int m_destacado = 0;   // 0 = Jogar, 1 = Como jogar, 2 = Sair
};

#endif