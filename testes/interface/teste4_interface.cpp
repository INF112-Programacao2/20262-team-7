#include "../../include/core/core.h"
#include "Tabuleiro.h"
#include "FabricaDeEntidades.h"
#include "ControlarPartida/Partida.h"
#include "ControlarPartida/Fase.h"

int main() {
    try {
        // Declarada antes da Aplicacao: so e apagada depois que ela fecha
        ConfigOnda onda = {{ {"prova_surpresa", 3, 20} }};
        Fase fase("Teste", "facil", Mapa::LINHAS_JOGO, Mapa::COLUNAS_JOGO,
                  100, 10, {"estudante", "professor", "monitor", "cozinheiro"}, {onda});
        Partida partida(fase);

        // A Partida e dona do tabuleiro e apaga no destrutor
        Tabuleiro& tabuleiro = partida.getTabuleiro();
        tabuleiro.validar_e_posicionar(FabricaDeEntidades::criar_defensor("estudante"),  1, 2);
        tabuleiro.validar_e_posicionar(FabricaDeEntidades::criar_defensor("professor"),  3, 2);
        tabuleiro.validar_e_posicionar(FabricaDeEntidades::criar_defensor("monitor"),    5, 2);
        tabuleiro.validar_e_posicionar(FabricaDeEntidades::criar_defensor("cozinheiro"), 7, 2);

        Aplicacao app;
        app.setPartida(&partida);
        partida.iniciarPartida();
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