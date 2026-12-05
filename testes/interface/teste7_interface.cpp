#include "../../include/core/core.h"
#include "Tabuleiro.h"
#include "FabricaDeEntidades.h"
#include "ControlarPartida/Partida.h"
#include "ControlarPartida/Fase.h"

int main()
{
    try
    {
        // Onda 1: só Provas Surpresa, uma a cada 2 segundos
        ConfigOnda onda1 = {{{"prova_surpresa", 4, 20}}};

        // Onda 2: Provas Surpresa e Prazos de Entrega ao mesmo tempo
        ConfigOnda onda2 = {{{"prova_surpresa", 3, 15},
                             {"prazo_de_entrega", 3, 25}}};

        // Onda 3: Prazos de Entrega e duas Reprovações, mais espaçadas
        ConfigOnda onda3 = {{{"prazo_de_entrega", 4, 20},
                             {"reprovacao", 2, 40}}};

        // Teste para ver se a mesma semente gera sempre as mesmas linhas de inimigos: a primeira onda só começa depois de 10 segundos (100 passos de 0,1 s)
        onda1.atrasoPassos = 50; 

        // Declarada antes da Aplicacao: so e apagada depois que ela fecha
         Fase fase("Teste ondas", "media", Mapa::LINHAS_JOGO, Mapa::COLUNAS_JOGO,
                  10000, 10000
                  , {"estudante", "professor", "monitor", "cozinheiro"},
                  {onda1, onda2, onda3});
        Partida partida(fase);

        Aplicacao app;
        app.setPartida(&partida);
        app.rodar();
    }
    catch (const ImagemNaoEncontradaException &e)
    {
        std::cerr << "[ERRO] " << e.what() << "\n"
                  << "Rode o programa a partir da raiz do projeto (onde fica a pasta assets/)."
                  << std::endl;
        return 1;
    }
    catch (const std::exception &e)
    {
        std::cerr << "[ERRO] " << e.what() << std::endl;
        return 1;
    }
    return 0;
}