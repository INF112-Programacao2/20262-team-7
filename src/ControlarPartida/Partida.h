#ifndef Partida_h
#define Partida_h

#include "Estado/EstadoPartidaIF.h"
#include "Fase.h"

class Tabuleiro;
class Economia;
class Nucleo;
class GerenciadorDeOndas;

class Partida : public EstadoPartidaIF {
private:
    // Sem relógio ainda, 1 ciclo = 1 passo = 0,1 segundo (a mesma convenção dos testes)
    const float PASSO_DE_TEMPO = 0.1f;

    Fase fase;
    EstadoPartidaIF* estadoAtual;
    float tempoDecorrido;

    // A Partida é dona de tudo o que é criado a partir da fase
    Tabuleiro* tabuleiro;
    Economia* economia;
    Nucleo* nucleo;
    GerenciadorDeOndas* ondas;

    // Depois de cada ciclo: declara derrota ou vitória, ou passa para a próxima onda
    void verificarFim();

    void montar();   // cria os objetos com os parâmetros da fase
    void liberar();  // apaga os objetos criados por montar()

public:
    // Lança std::invalid_argument se a fase for inválida (ver GerenciadorDeOndas)
    Partida(const Fase& fase);
    ~Partida();

    // Cópia proibida, para não apagar os mesmos ponteiros duas vezes
    Partida(const Partida&) = delete;
    Partida& operator=(const Partida&) = delete;

    // Avança 1 passo (0,1 s) se a partida estiver em andamento; nos outros estados não faz nada
    void executarCiclo();
    void setEstado(EstadoPartidaIF* estado);
    EstadoPartidaIF* getEstado() const;

    void iniciarPartida() override;
    void pausarPartida() override;
    void retomarPartida() override;
    void finalizarPartida() override;
    bool estaEmAndamento() const override;

    // Volta a fase ao estado inicial (tabuleiro vazio, saldo, núcleo e ondas do começo)
    // e a partida para "não iniciada". A confirmação do jogador é feita pela interface.
    void reiniciarPartida();

    // Usados pela lógica do jogo para encerrar a partida
    void declararVitoria();
    void declararDerrota();

    const Fase& getFase() const;
    Tabuleiro& getTabuleiro();
    Economia& getEconomia();
    Nucleo& getNucleo();
    GerenciadorDeOndas& getGerenciadorDeOndas();
    float getTempoDecorrido() const;

    // Perguntam ao estado atual se a partida acabou (a tela usa para trocar de tela)
    bool venceu() const;
    bool perdeu() const;
};

#endif // Partida_h
