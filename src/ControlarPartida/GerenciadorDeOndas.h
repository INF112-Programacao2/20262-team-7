#ifndef GERENCIADOR_DE_ONDAS_H
#define GERENCIADOR_DE_ONDAS_H

#include <cstddef>
#include <string>
#include <vector>
#include <random>
#include "ConfigOnda.h"

class Fase;
class Tabuleiro;

// Controla as ondas de inimigos de uma fase: qual onda está em andamento,
// quais inimigos ainda vão aparecer e quando a onda terminou.
class GerenciadorDeOndas {
private:
    // Um inimigo que ainda vai aparecer na onda atual
    struct Aparicao {
        int passo;          // passo da onda em que ele entra no tabuleiro
        std::string tipo;
    };

    std::vector<ConfigOnda> _cronograma;
    int _linhas;
    int _colunas;
    int _ondaAtual;                    // posição no cronograma (começa em 0)
    std::vector<Aparicao> _aparicoes;  // da onda atual, em ordem de passo
    std::size_t _proxima;              // próxima aparição a ser executada
    int _passoDaOnda;                  // passos desde que a onda atual começou
    std::mt19937 _gerador;                // distribui os inimigos entre as linhas, em rodízio
    double _fatorReforco;              // multiplica a vida dos inimigos que entram

    // A cada onda, a vida dos inimigos que entram é multiplicada por este valor
    const double AUMENTO_POR_ONDA = 1.25;

    // Monta a lista de aparições da onda atual a partir do cronograma
    void prepararOnda();

public:
    // Lança std::invalid_argument se a fase não tiver pelo menos 1 linha e 1 coluna
    GerenciadorDeOndas(const Fase& fase);

    // Avança um passo de tempo: faz entrar no tabuleiro os inimigos da onda
    // que já devem ter aparecido. Eles nascem fora do tabuleiro, à direita,
    // em uma linha sorteada. Com a mesma semente da fase, o sorteio se repete igual.
    void gerarInimigos(Tabuleiro& tabuleiro);

    // Passa para a próxima onda e deixa os inimigos mais resistentes.
    // Na última onda, não faz nada.
    void aumentarDificuldade();

    // Verdadeiro quando todos os inimigos da onda já entraram e não resta nenhum no tabuleiro
    bool ondaTerminou(const Tabuleiro& tabuleiro) const;
    bool ultimaOndaTerminou(const Tabuleiro& tabuleiro) const;

    int getOndaAtual() const;    // começa em 1, para mostrar ao jogador
    int getTotalOndas() const;
};

#endif // GERENCIADOR_DE_ONDAS_H
