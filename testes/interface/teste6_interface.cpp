#include "../../include/core/core.h"
#include "Tabuleiro.h"
#include "FabricaDeEntidades.h"
#include "ControlarPartida/Partida.h"
#include "ControlarPartida/Fase.h"

int main() {
    try {
        // Onda 1: só Provas Surpresa, uma a cada 2 segundos
        ConfigOnda onda1 = {{ {"prova_surpresa", 4, 20} }};

        // Onda 2: Provas Surpresa e Prazos de Entrega ao mesmo tempo
        ConfigOnda onda2 = {{ {"prova_surpresa", 3, 15},
                              {"prazo_de_entrega", 3, 25} }};

        // Onda 3: Prazos de Entrega e duas Reprovações, mais espaçadas
        ConfigOnda onda3 = {{ {"prazo_de_entrega", 4, 20},
                              {"reprovacao", 2, 40} }};

        // Declarada antes da Aplicacao: so e apagada depois que ela fecha
        Fase fase("Teste ondas", "media", Mapa::LINHAS_JOGO, Mapa::COLUNAS_JOGO,
                  200, 20, {"estudante", "professor", "monitor", "cozinheiro"},
                  {onda1, onda2, onda3});
        Partida partida(fase);

        // Defensores só em algumas linhas, para as outras deixarem inimigos passar
        Tabuleiro& tabuleiro = partida.getTabuleiro();
        tabuleiro.validar_e_posicionar(FabricaDeEntidades::criar_defensor("estudante"),  1, 2);
        tabuleiro.validar_e_posicionar(FabricaDeEntidades::criar_defensor("professor"),  3, 2);
        tabuleiro.validar_e_posicionar(FabricaDeEntidades::criar_defensor("monitor"),    5, 2);
        tabuleiro.validar_e_posicionar(FabricaDeEntidades::criar_defensor("cozinheiro"), 7, 2);

        Aplicacao app;
        app.setPartida(&partida);
        app.rodar();
    } catch (const ImagemNaoEncontradaException& e) {
        std::cerr << "[ERRO] " << e.what() << "\n"
                  << "Rode o programa a partir da raiz do projeto (onde fica a pasta assets/)."
                  << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "[ERRO] " << e.what() << std::endl;
        return 1;
    }
    return 0;
}