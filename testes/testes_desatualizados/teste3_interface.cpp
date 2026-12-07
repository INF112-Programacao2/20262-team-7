#include "../../include/core/core.h"
#include "Tabuleiro.h"
#include "FabricaDeEntidades.h"
#include "Projetil.h"

int main() {
    try {
        // Declarado antes da Aplicacao: so e apagado depois que ela fecha
        Tabuleiro tabuleiro(Mapa::LINHAS_JOGO, Mapa::COLUNAS_JOGO);

        // O Tabuleiro e dono dos ponteiros e apaga no destrutor
        tabuleiro.validar_e_posicionar(FabricaDeEntidades::criar_defensor("estudante"),  1, 2);
        tabuleiro.validar_e_posicionar(FabricaDeEntidades::criar_defensor("professor"),  3, 2);
        tabuleiro.validar_e_posicionar(FabricaDeEntidades::criar_defensor("monitor"),    5, 2);
        tabuleiro.validar_e_posicionar(FabricaDeEntidades::criar_defensor("cozinheiro"), 7, 2);

        tabuleiro.adicionar_inimigo(FabricaDeEntidades::criar_inimigo("prova_surpresa",   1, 10.0));
        tabuleiro.adicionar_inimigo(FabricaDeEntidades::criar_inimigo("prazo_de_entrega", 3, 11.0));
        tabuleiro.adicionar_inimigo(FabricaDeEntidades::criar_inimigo("reprovacao",       5,  9.0));

        tabuleiro.adicionar_projetil(new Projetil(1, 4.0, 0.5, 10, Mapa::COLUNAS_JOGO));

        Aplicacao app;
        //app.setTabuleiro(&tabuleiro);
        app.rodar();
    } catch (const AssetNaoEncontradoException& e) {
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