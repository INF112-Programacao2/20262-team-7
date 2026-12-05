#include "ProvaSurpresa.h"

// Valores provisórios. Vida e dano seguem a tabela do README.
// Os tempos estão em passos (10 passos = 1 segundo).
static const int VIDA = 25;
static const double VELOCIDADE = 0.125;    // colunas por passo (1 coluna a cada 8 passos)
static const int DANO = 5;
static const int INTERVALO_DE_ATAQUE = 10; // passos entre ataques (1 s)
static const int RECOMPENSA = 10;          // pago ao jogador quando o inimigo é derrotado

ProvaSurpresa::ProvaSurpresa(int _linha, double _coluna) :
  Inimigo(_linha, _coluna, VIDA, VELOCIDADE, DANO, INTERVALO_DE_ATAQUE, RECOMPENSA) {}

std::string ProvaSurpresa::get_nome() const {
  return "Prova Surpresa";
}
