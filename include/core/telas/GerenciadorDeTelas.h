#ifndef GERENCIADORDETELAS_H
#define GERENCIADORDETELAS_H
#include <map>
#include <memory>
#include <SFML/Graphics.hpp>
#include "Estado.h"
#include "Tela.h"
#include "ComponentesTela.h"

class Aplicacao;
class Interface;
class Partida;
// O que a tela de confirmação está perguntando
enum class AcaoConfirmacao { Reiniciar, Sair };

// Gerencia a tela atual do jogo (menu, jogando, pausado, vitoria, derrota)
class GerenciadorDeTelas {
    public:
        GerenciadorDeTelas(Aplicacao& app, Interface& interface);
        ComponentesTela& ui();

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

        void voltarDoComoJogar();  // fecha a tela Como jogar e volta para a tela de onde veio
        Estado getOrigemComoJogar() const { return m_origemComoJogar; }
        void continuarDoComoJogar();  // Enter no Como jogar: começa o jogo ou volta ao estado em que estava

        // Tela de confirmação (Sim/Não) antes de reiniciar ou sair da partida
        void pedirConfirmacao(AcaoConfirmacao acao); // abre a tela de confirmação
        void confirmar();                            // Sim: reinicia ou sai
        void cancelar();                             // Não: volta para onde estava
        AcaoConfirmacao getAcaoPendente() const { return m_acaoPendente; }

    private:
        Tela& telaAtual();

        ComponentesTela m_ui;

        Aplicacao& m_app;
        Estado m_estado = Estado::Inicial;
        std::map<Estado, std::unique_ptr<Tela>> m_telas;

        Estado m_origemComoJogar = Estado::Inicial; // de qual tela o jogador abriu o Como jogar

        AcaoConfirmacao m_acaoPendente = AcaoConfirmacao::Reiniciar; // o que a confirmação está perguntando
        Estado m_origemConfirmacao = Estado::Jogando;                // de onde veio (Jogando ou Pausado)
};

#endif


