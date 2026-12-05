#ifndef TELAPAUSE
#define TELAPAUSE
#include "Tela.h"

// Tela de pause do jogo (botões de continuar, reiniciar, como jogar e voltar à tela inicial)
class TelaPause : public Tela {
    public:
        TelaPause(GerenciadorDeTelas& gerenciador, Interface& interface);

        void desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) override;
        void tratarClique(sf::Vector2f pos) override;
        void tratarTecla(sf::Keyboard::Key tecla) override;
        bool desenhaJogoAoFundo() const override {return true;} // desenha o jogo por trás da tela de pause

    private:
        Botao m_continuar;
        Botao m_reiniciar;
        Botao m_comoJogar;
        Botao m_menu;
};

#endif