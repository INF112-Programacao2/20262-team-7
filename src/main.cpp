// Ponto de entrada do jogo: monta a fase, cria a partida e abre a janela.
// Para compilar e executar, rode "make IniciarPartida" na raiz do projeto
// (é na raiz que fica a pasta assets/, de onde saem as imagens e as fontes).

#include <iostream>
#include "core/core.h"                  // Aplicacao: janela, mapa, telas e loop principal
#include "ControlarPartida/Partida.h"
#include "ControlarPartida/Fase.h"

// Monta a fase que o jogo vai executar. Enquanto não existe um catálogo de
// fases, ela é definida aqui, na própria main.
Fase criarFase() {
    // Cada ConfigOnda é uma onda; cada {"tipo", quantidade, intervalo} é um grupo
    // de inimigos do mesmo tipo. O intervalo é em passos (1 passo = 0,1 s),
    // então 20 significa um inimigo a cada 2 segundos.

    // Onda 1: só Provas Surpresa
    ConfigOnda onda1 = {{{"prova_surpresa", 4, 20}}};

    // Onda 2: Provas Surpresa e Prazos de Entrega ao mesmo tempo
    ConfigOnda onda2 = {{{"prova_surpresa", 3, 15},
                         {"prazo_de_entrega", 3, 25}}};

    // Onda 3: Prazos de Entrega e duas Reprovações (o chefe), mais espaçadas
    ConfigOnda onda3 = {{{"prazo_de_entrega", 4, 20},
                         {"reprovacao", 2, 40}}};

    // Tempo para o jogador posicionar os primeiros defensores: a onda 1
    // só começa depois de 10 segundos (100 passos de 0,1 s)
    onda1.atrasoPassos = 100;

    // Parâmetros: nome, dificuldade, linhas e colunas do tabuleiro (as dimensões
    // da área jogável do mapa), saldo inicial de fichas, vida do núcleo,
    // defensores liberados (nomes da FabricaDeEntidades) e as ondas, em ordem.
    return Fase("Fase 1", "media", Mapa::LINHAS_JOGO, Mapa::COLUNAS_JOGO,
                200, 20, {"estudante", "professor", "monitor", "cozinheiro"},
                {onda1, onda2, onda3});
}

int main() {
    try {
        // A fase e a partida são declaradas ANTES da Aplicacao porque ela guarda
        // um ponteiro para a partida: assim a partida só é apagada depois que a
        // janela fecha (as variáveis locais são destruídas na ordem inversa).
        // A Partida faz uma cópia da fase, e é ela que apaga o tabuleiro, a
        // economia, o núcleo e as ondas.
        Fase fase = criarFase();
        Partida partida(fase);

        Aplicacao app;
        app.setPartida(&partida);
        app.rodar();   // loop do jogo; só volta quando a janela é fechada
    }
    catch (const ImagemNaoEncontradaException& e) {
        // Acontece quando o programa não é executado a partir da raiz do projeto
        std::cerr << "[ERRO] " << e.what() << "\n"
                  << "Rode o programa a partir da raiz do projeto (onde fica a pasta assets/)."
                  << std::endl;
        return 1;
    }
    catch (const std::exception& e) {
        // Qualquer outro erro, como uma fase inválida (std::invalid_argument)
        std::cerr << "[ERRO] " << e.what() << std::endl;
        return 1;
    }
    return 0;
}