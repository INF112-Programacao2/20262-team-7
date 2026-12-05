#ifndef TELAMENU
#define TELAMENU
#include "Tela.h"

// Tela de escolha do modo de jogo (botões Interativo, Headless e Enter)
class TelaMenu : public Tela {
    public:
        TelaMenu(GerenciadorDeTelas& gerenciador, Interface& interface);

        void desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) override;
        void tratarClique(sf::Vector2f pos) override;
        void tratarTecla(sf::Keyboard::Key tecla) override;
        void tratarMouseMovido(sf::Vector2f pos) override;
        void aoSair() override { m_linhaHeadless1.clear(); m_linhaHeadless2.clear(); } // some o resultado ao sair da tela

    private:
        Botao m_interativo;
        Botao m_headless;
        Botao m_enter;

        int m_destacado = 0;          // botão em destaque (amarelo): 0 = Interativo, 1 = Headless
        
        // Resultado do modo headless, mostrado embaixo dos botoes (vazio = nada a mostrar)
        std::string m_linhaHeadless1;
        std::string m_linhaHeadless2;
        sf::Color m_corHeadless = sf::Color::White;

        void escolher(int modo);
        void executarHeadless(); // le headless/entrada.txt e grava headless/saida.txt
};

#endif