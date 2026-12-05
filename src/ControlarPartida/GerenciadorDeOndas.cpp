#include <algorithm>
#include <stdexcept>
#include "GerenciadorDeOndas.h"
#include "Fase.h"
#include "../Tabuleiro.h"
#include "../Inimigo.h"
#include "../FabricaDeEntidades.h"

GerenciadorDeOndas::GerenciadorDeOndas(const Fase& fase)
    : _cronograma(fase.getCronograma()), _linhas(fase.getLinhas()), _colunas(fase.getColunas()),
      _ondaAtual(0), _proxima(0), _passoDaOnda(0), _gerador(fase.getSemente()), _fatorReforco(1.0)  {
    if (_linhas <= 0 || _colunas <= 0)
        throw std::invalid_argument("A fase precisa ter pelo menos 1 linha e 1 coluna.");
    prepararOnda();
}

void GerenciadorDeOndas::prepararOnda() {
    _aparicoes.clear();
    _proxima = 0;
    _passoDaOnda = 0;
    if (_ondaAtual >= getTotalOndas())
        return;

    // Passo negativo = a onda espera esse tempo antes de soltar o primeiro inimigo
    _passoDaOnda = -_cronograma[_ondaAtual].atrasoPassos;

    for (const GrupoDeInimigos& grupo : _cronograma[_ondaAtual].grupos)
        for (int i = 0; i < grupo.quantidade; i++)
            _aparicoes.push_back({i * grupo.intervaloPassos, grupo.tipo});

    // stable_sort mantém a ordem dos grupos quando dois inimigos entram no mesmo passo
    std::stable_sort(_aparicoes.begin(), _aparicoes.end(),
        [](const Aparicao& a, const Aparicao& b) { return a.passo < b.passo; });
}

void GerenciadorDeOndas::gerarInimigos(Tabuleiro& tabuleiro) {
    while (_proxima < _aparicoes.size() && _aparicoes[_proxima].passo <= _passoDaOnda) {
        // Sorteia a linha de 0 a _linhas - 1, com a mesma chance para todas.
        // O gerador é um membro e nunca é recriado: a sequência de linhas segue
        // de uma onda para a outra, e só se repete numa nova partida (mesma semente).
        std::uniform_int_distribution<int> sorteio(0, _linhas - 1);
        int linha = sorteio(_gerador);

        // A coluna _colunas é a primeira fora do tabuleiro, à direita.
        // Um tipo desconhecido lança std::invalid_argument (vem da fábrica).
        Inimigo* inimigo = FabricaDeEntidades::criar_inimigo(_aparicoes[_proxima].tipo, linha, _colunas);
        inimigo->aplicar_reforco(_fatorReforco);
        tabuleiro.adicionar_inimigo(inimigo);
        _proxima++;
    }
    _passoDaOnda++;
}

void GerenciadorDeOndas::aumentarDificuldade() {
    if (_ondaAtual >= getTotalOndas() - 1)
        return;

    _ondaAtual++;
    _fatorReforco *= AUMENTO_POR_ONDA;
    prepararOnda();
}

bool GerenciadorDeOndas::ondaTerminou(const Tabuleiro& tabuleiro) const {
    return _proxima >= _aparicoes.size() && !tabuleiro.tem_inimigos();
}

bool GerenciadorDeOndas::ultimaOndaTerminou(const Tabuleiro& tabuleiro) const {
    return _ondaAtual >= getTotalOndas() - 1 && ondaTerminou(tabuleiro);
}

int GerenciadorDeOndas::getOndaAtual() const {
    return _ondaAtual + 1;
}

int GerenciadorDeOndas::getTotalOndas() const {
    return (int)_cronograma.size();
}
