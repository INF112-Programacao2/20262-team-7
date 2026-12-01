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
    Fase fase;
    EstadoPartidaIF* estadoAtual;
    float tempoDecorrido;

    // A Partida é dona de tudo o que é criado a partir da fase
    Tabuleiro* tabuleiro;
    Economia* economia;
    Nucleo* nucleo;
    GerenciadorDeOndas* ondas;

    void montar();   // cria os objetos com os parâmetros da fase
    void liberar();  // apaga os objetos criados por montar()

public:
    // Lança std::invalid_argument se a fase for inválida (ver GerenciadorDeOndas)
    Partida(const Fase& fase);
    ~Partida();

    // Cópia proibida, para não apagar os mesmos ponteiros duas vezes
    Partida(const Partida&) = delete;
    Partida& operator=(const Partida&) = delete;

    void executarCiclo();
    void setEstado(EstadoPartidaIF* estado);
    EstadoPartidaIF* getEstado() const;

    void iniciarPartida() override;
    void pausarPartida() override;
    void retomarPartida() override;
    void finalizarPartida() override;

    // Usados pela lógica do jogo para encerrar a partida
    void declararVitoria();
    void declararDerrota();

    const Fase& getFase() const;
    Tabuleiro& getTabuleiro();
    Economia& getEconomia();
    Nucleo& getNucleo();
    GerenciadorDeOndas& getGerenciadorDeOndas();
    float getTempoDecorrido() const;
};

#endif // Partida_h
