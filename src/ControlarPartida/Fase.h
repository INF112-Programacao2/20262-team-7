#ifndef FASE_H
#define FASE_H

#include <string>
#include <vector>
#include "ConfigOnda.h"


class Fase {
private:
    std::string _nome;
    std::string _dificuldade;
    int _linhas;
    int _colunas;
    int _saldoInicial;
    int _vidaInicialNucleo;
    std::vector<std::string> _defensoresDisponiveis; // nomes aceitos pela FabricaDeEntidades
    std::vector<ConfigOnda> _cronograma;             // uma entrada por onda
    unsigned int _semente;                           // semente do sorteio da linha de cada inimigo
public:
    Fase(const std::string& nome, const std::string& dificuldade,
         int linhas, int colunas, int saldoInicial, int vidaInicialNucleo,
         const std::vector<std::string>& defensoresDisponiveis,
         const std::vector<ConfigOnda>& cronograma, unsigned int semente = 1);

    void getInfo() const;
    std::string getNome() const;
    std::string getDificuldade() const;
    int getLinhas() const;
    int getColunas() const;
    int getSaldoInicial() const;
    int getVidaInicialNucleo() const;
    const std::vector<std::string>& getDefensoresDisponiveis() const;
    const std::vector<ConfigOnda>& getCronograma() const;
    int getTotalOndas() const;
    // A mesma semente gera sempre as mesmas linhas, então a mesma fase e as mesmas
    // jogadas dão o mesmo resultado (importante para o modo headless e para os testes).
    // Para uma partida diferente a cada vez, passe outra semente, por exemplo time(nullptr).
    unsigned int getSemente() const;
};

#endif // FASE_H
