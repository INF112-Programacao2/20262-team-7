#ifndef TELACOMOJOGAR
#define TELACOMOJOGAR
#include "Tela.h"

// Tela com as instruções do jogo (objetivo, controles e atalhos)
class TelaComoJogar : public Tela {
    public:
        TelaComoJogar(GerenciadorDeTelas& gerenciador, Interface& interface);

        void desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) override;
        void tratarClique(sf::Vector2f pos) override;
        void tratarTecla(sf::Keyboard::Key tecla) override;
        bool desenhaJogoAoFundo() const override; // se veio do jogo, mostra o jogo congelado por trás

    private:
        Botao m_continuar;
};

#endif