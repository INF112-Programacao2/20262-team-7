#ifndef TELA
#define TELA
#include <SFML/Graphics.hpp>
#include <string>

class GerenciadorDeTelas;
class Interface;

// Representa um botão na tela (ex: botão de jogar, botão de sair, etc)
struct Botao {
    sf::FloatRect area; // área do botão (em pixels)
    std::string texto; // texto do botão
    std::string tecla = "";  // etiqueta de tecla
};

// Representa uma tela do jogo (menu, jogando, pausado, vitoria, derrota)
class Tela {
    public:
        Tela(GerenciadorDeTelas& gerenciador, Interface& interface) : m_gerenciador(gerenciador), m_interface(interface) {}
        virtual ~Tela() = default;

        virtual void desenhar(sf::RenderWindow& janela, sf::Vector2f mouse) = 0;
        virtual void tratarClique(sf::Vector2f pos) = 0;

        virtual void atualizar(float /*dt*/){}
        virtual void tratarTecla(sf::Keyboard::Key /*tecla*/) {}
        virtual void tratarCliqueDireito() {}
        virtual void tratarSoltar(sf::Vector2f /*pos*/) {}
        virtual void tratarMouseMovido(sf::Vector2f /*pos*/) {}

        virtual void aoSair(){} // chamado quando a tela deixa de ser a tela atual (ex: sair do menu, pausar o jogo, etc)
        virtual void resetar(){} // reseta a tela para o estado inicial (ex: reiniciar partida, voltar ao menu, etc)

        virtual bool desenhaJogoAoFundo() const { return false; } // se true, desenha o jogo por trás da tela (ex: pause)

    protected:
        // Acesso ao gerenciador de telas e à interface para desenhar imagens, textos, etc
        GerenciadorDeTelas& m_gerenciador;
        Interface& m_interface;
};

#endif