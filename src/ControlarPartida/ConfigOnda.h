#ifndef CONFIG_ONDA_H
#define CONFIG_ONDA_H

#include <string>
#include <vector>

// Um grupo de inimigos do mesmo tipo dentro de uma onda.
// Os inimigos do grupo entram no tabuleiro um a um, com 'intervaloPassos'
// de diferença entre eles (1 passo = 0,1 segundo).
struct GrupoDeInimigos {
    std::string tipo;     // "prova_surpresa", "prazo_de_entrega" ou "reprovacao"
    int quantidade;
    int intervaloPassos;
};

// Uma onda é formada por um ou mais grupos
struct ConfigOnda {
    std::vector<GrupoDeInimigos> grupos;
    int atrasoPassos = 0;   // passos de espera antes da onda começar (1 passo = 0,1 s). 100 = 10 s
};

#endif // CONFIG_ONDA_H
