#include <iostream>
#include "Fase.h"

Fase::Fase(const std::string& nome, const std::string& dificuldade,
           int linhas, int colunas, int saldoInicial, int vidaInicialNucleo,
           const std::vector<std::string>& defensoresDisponiveis,
           const std::vector<ConfigOnda>& cronograma,
           unsigned int semente)
    : _nome(nome), _dificuldade(dificuldade), _linhas(linhas), _colunas(colunas),
      _saldoInicial(saldoInicial), _vidaInicialNucleo(vidaInicialNucleo),
      _defensoresDisponiveis(defensoresDisponiveis), _cronograma(cronograma), _semente(semente) {
}

void Fase::getInfo() const {
    std::cout << "Nome: " << _nome << std::endl;
    std::cout << "Dificuldade: " << _dificuldade << std::endl;
    std::cout << "Tabuleiro: " << _linhas << " linhas x " << _colunas << " colunas" << std::endl;
    std::cout << "Saldo Inicial: " << _saldoInicial << std::endl;
    std::cout << "Vida Inicial do Núcleo: " << _vidaInicialNucleo << std::endl;
    std::cout << "Ondas: " << _cronograma.size() << std::endl;
    std::cout << "Defensores disponíveis:";
    for (const std::string& defensor : _defensoresDisponiveis)
        std::cout << " " << defensor;
    std::cout << std::endl;
}

std::string Fase::getNome() const { return _nome; }
std::string Fase::getDificuldade() const { return _dificuldade; }
int Fase::getLinhas() const { return _linhas; }
int Fase::getColunas() const { return _colunas; }
int Fase::getSaldoInicial() const { return _saldoInicial; }
int Fase::getVidaInicialNucleo() const { return _vidaInicialNucleo; }
const std::vector<std::string>& Fase::getDefensoresDisponiveis() const { return _defensoresDisponiveis; }
const std::vector<ConfigOnda>& Fase::getCronograma() const { return _cronograma; }
int Fase::getTotalOndas() const { return (int)_cronograma.size(); }
unsigned int Fase::getSemente() const { return _semente; }