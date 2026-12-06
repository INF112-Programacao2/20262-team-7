#ifndef TELAHEADLESS
#define TELAHEADLESS
#include "Tela.h"
#include "Headless/ExecutorHeadless.h"

// Tela mostrada depois que o modo headless gera o relatório: avisa que deu certo e
// diz onde o arquivo foi salvo 
class TelaHeadless : public Tela {
    public:
        TelaHeadless(GerenciadorDeTelas& gerenciador, Interface& interface);

        void desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) override;
        void tratarClique(sf::Vector2f pos) override;
        void tratarTecla(sf::Keyboard::Key tecla) override;
        void tratarMouseMovido(sf::Vector2f pos) override;
        void aoSair() override { m_destacado = 0; } 

    private:
        Botao m_voltar;
        Botao m_sair;

        int m_destacado = 0; // botão em destaque (amarelo): 0 = Voltar, 1 = Sair

        void voltar(); // volta para a tela inicial
        void sair();   // fecha o jogo
};

#endif