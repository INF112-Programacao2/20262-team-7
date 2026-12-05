#ifndef GERENCIADORDETELAS_H
#define GERENCIADORDETELAS_H
#include <map>
#include <memory>
#include <SFML/Graphics.hpp>
#include "Estado.h"
#include "Tela.h"

class Aplicacao;
class Interface;
class Partida;

// Gerencia a tela atual do jogo (menu, jogando, pausado, vitoria, derrota)
class GerenciadorDeTelas {
    public:
        GerenciadorDeTelas(Aplicacao& app, Interface& interface);

        // Atualiza a tela atual (chamado a cada frame)
        void atualizar(float dt);
        void desenhar(sf::RenderWindow& janela, sf::Vector2f mouse);
        void tratarClique(sf::Vector2f pos);
        void tratarCliqueDireito();
        void tratarSoltar(sf::Vector2f pos);
        void tratarMouseMovido(sf::Vector2f pos);
        void tratarTecla(sf::Keyboard::Key tecla);

        void mudarEstado(Estado novo); // muda a tela atual para a tela correspondente ao estado 'novo'
        Estado getEstado() const { return m_estado; };
        void reiniciarPartida();         // começa uma partida nova do zero e já volta a jogar
        
        // Retorna a partida atual, se houver, ou nullptr caso contrário
        Partida* getPartida() const;
        void fechar();

    private:
        Tela& telaAtual();

        Aplicacao& m_app;
        Estado m_estado = Estado::Inicial;
        std::map<Estado, std::unique_ptr<Tela>> m_telas;
};

#endif


