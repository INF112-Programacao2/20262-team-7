#include <iostream>
#include "../include/core/core.h"
#include "ControlarPartida/Partida.h"
#include "ControlarPartida/Fase.h"

Fase criarFase() {
    ConfigOnda onda1 = {{{"prova_surpresa", 4, 20}}};

    ConfigOnda onda2 = {{{"prova_surpresa", 3, 15},
                         {"prazo_de_entrega", 3, 25}}};

    ConfigOnda onda3 = {{{"prazo_de_entrega", 4, 20},
                         {"reprovacao", 2, 40}}};

    onda1.atrasoPassos = 100;

    return Fase("Fase 1", "media", Mapa::LINHAS_JOGO, Mapa::COLUNAS_JOGO,
                200, 20, {"estudante", "professor", "monitor", "cozinheiro"},
                {onda1, onda2, onda3});
}

int main() {
    try {
        Fase fase = criarFase();
        Partida partida(fase);

        Aplicacao app;
        app.setPartida(&partida);
        app.rodar();
    }
    catch (const ImagemNaoEncontradaException& e) {
        std::cerr << "[ERRO] " << e.what() << "\n"
                  << "Rode o programa a partir da raiz do projeto (onde fica a pasta assets/)."
                  << std::endl;
        return 1;
    }
    catch (const std::exception& e) {
        std::cerr << "[ERRO] " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
