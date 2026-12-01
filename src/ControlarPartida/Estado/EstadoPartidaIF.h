#ifndef EstadoPartidaIF_h
#define EstadoPartidaIF_h

class EstadoPartidaIF {
public:
    virtual ~EstadoPartidaIF() = default;
    virtual void iniciarPartida() = 0;
    virtual void pausarPartida() = 0;
    virtual void retomarPartida() = 0;
    virtual void finalizarPartida() = 0;

    // Só o estado em andamento deixa o jogo avançar (pausa, vitória e derrota congelam tudo)
    virtual bool estaEmAndamento() const { return false; }
};
#endif // EstadoPartidaIF_h 