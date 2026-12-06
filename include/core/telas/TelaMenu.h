#ifndef TELAMENU
#define TELAMENU
#include "Tela.h"

// Tela de escolha do modo de jogo: dois cartões (Interativo e Headless) e o botão Voltar
class TelaMenu : public Tela {
    public:
        TelaMenu(GerenciadorDeTelas& gerenciador, Interface& interface);

        void desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) override;
        void tratarClique(sf::Vector2f pos) override;
        void tratarTecla(sf::Keyboard::Key tecla) override;
        void tratarMouseMovido(sf::Vector2f pos) override;
        void aoSair() override { m_linhaHeadless1.clear(); m_linhaHeadless2.clear(); } // some o resultado ao sair da tela

    private:
        sf::FloatRect m_interativo; // área do cartão Interativo
        sf::FloatRect m_headless;   // área do cartão Headless
        Botao m_voltar;

        int m_destacado = 0;  // cartão em destaque (amarelo): 0 = Interativo, 1 = Headless

        // Resultado do modo headless: aparece no lugar da descrição do cartão Headless (vazio = nada a mostrar)
        std::string m_linhaHeadless1;
        std::string m_linhaHeadless2;
        sf::Color m_corHeadless = sf::Color::White;

        void escolher(int modo);
        void voltar();
        bool executarHeadless(); // le headless/entrada.txt e grava headless/saida.txt -> se executou, retorna true
};

#endif