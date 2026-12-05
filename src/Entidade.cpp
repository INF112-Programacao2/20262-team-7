#include "Entidade.h"

// Relógio global de ciclos, só para o efeito visual de dano
int Entidade::relogio_passos = 0;

Entidade::Entidade(int _linha, double _coluna, int vidaMaxima) :
  linha(_linha), coluna(_coluna), vida(vidaMaxima), vida_maxima(vidaMaxima),
  passo_do_dano(-1000), ultimo_dano(0) {} // -1000 = "nunca levou dano"

Entidade::~Entidade() {}

// Todas as entidades são vulneraveis, pois bloqueiam o caminho uma das outras
void Entidade::receber_dano(int dano) {
    // Registra para o efeito visual. Dois golpes no mesmo ciclo somam.
    ultimo_dano = (passo_do_dano == relogio_passos) ? ultimo_dano + dano : dano;
    passo_do_dano = relogio_passos;

    if(vida-dano>=0)
      vida-=dano;
    else
      vida=0;
}

bool Entidade::esta_viva() {
    return vida>0;  
}

int Entidade::get_linha() {
    return linha;
}

double Entidade::get_coluna() {
    return coluna;
}

void Entidade::set_posicao(int _linha, double _coluna) {
  linha=_linha;
  coluna=_coluna;
}

int Entidade::get_vida() {
  return vida;
}

int Entidade::get_vida_maxima() {
    return vida_maxima;
}