#include "../../include/core/core.h"

// Teste 2 de interface: igual ao teste 1 (abre a janela e desenha o mapa),
// mas com os personagens (defensores, inimigos e nucleo) parados no mapa.

int main() {
    Aplicacao app(true); // true = desenha tambem os personagens

    app.rodar();

    return 0;
}