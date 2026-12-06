#ifndef TELAPAUSE
#define TELAPAUSE
#include "Tela.h"

// Tela de pause (Continuar, Reiniciar, Como jogar e Sair)
class TelaPause : public Tela {
    public:
        TelaPause(GerenciadorDeTelas& gerenciador, Interface& interface);

        void desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) override;
        void tratarClique(sf::Vector2f pos) override;
        void tratarTecla(sf::Keyboard::Key tecla) override;
        void tratarMouseMovido(sf::Vector2f pos) override;
        void aoSair() override { m_destacado = 0; } // ao reabrir, o destaque volta para "Continuar"
        bool desenhaJogoAoFundo() const override { return true; } // desenha o jogo por trás

    private:
        static constexpr int QTD = 4;
        Botao m_botoes[QTD]; // 0 Continuar, 1 Reiniciar, 2 Como jogar, 3 Sair
        int m_destacado = 0; // botão em destaque (amarelo)

        void executar(int indice);
};

#endif