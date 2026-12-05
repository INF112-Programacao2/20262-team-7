#ifndef TELAMENU
#define TELAMENU
#include "Tela.h"

// Tela do menu principal do jogo (título e botões de jogar e sair)
class TelaMenu : public Tela {
    public:
        TelaMenu(GerenciadorDeTelas& gerenciador, Interface& interface);

        void desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) override;
        void tratarClique(sf::Vector2f pos) override;
        void tratarTecla(sf::Keyboard::Key tecla) override;
    
    private:
        Botao m_jogar;
        Botao m_sair;
};

#endif