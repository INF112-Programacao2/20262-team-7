#ifndef GERENCIADORDETELAS_H
#define GERENCIADORDETELAS_H
#include <map>
#include <memory>
#include <SFML/Graphics.hpp>
#include "EstadoTela.h"

class Aplicacao;
class Interface;
class Partida;

// Gerencia a tela atual do jogo (menu, jogando, pausado, vitoria, derrota)
class GerenciadorDeTelas {
    public:
        GerenciadorDeTelas(Aplicacao& app, Interface& interface);

        void atualizar(float dt);
        void desenhar(sf::RenderWindow& janela, sf::Vector2f mouse);
        void tratarClique(sf::Vector2f pos);
        void tratarCliqueDireito();
        void tratarSoltar(sf::Vector2f pos);
        void tratarMouseMovido(sf::Vector2f pos);
        void tratarTecla(sf::Keyboard::Key tecla);

        void mudarEstado(EstadoTela novo);
        EstadoTela getEstado() const;
        Partida* getPartida() const;
        void fechar();

    private:


        Aplicacao& m_app;
        Estado m_estado = Estado::Menu;
};

#endif


