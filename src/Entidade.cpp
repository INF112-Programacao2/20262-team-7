#include "Entidade.h"

// Relogio global de ciclos, so para os efeitos visuais
int Entidade::relogio_passos = 0;

// -1000 = "nunca aconteceu"
Entidade::Entidade(int _linha, double _coluna, int vidaMaxima) :
  linha(_linha), coluna(_coluna), vida(vidaMaxima), vida_maxima(vidaMaxima),
  passo_do_dano(-1000), ultimo_dano(0),
  passo_da_cura(-1000), ultima_cura(0),
  passo_do_ganho(-1000), ultimo_ganho(0),
  passo_da_acao(-1000) {}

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

void Entidade::avancar_relogio() {
    ++relogio_passos;
}

int Entidade::get_passos_desde_dano() const {
    return relogio_passos - passo_do_dano;
}

int Entidade::get_ultimo_dano() const {
    return ultimo_dano;
}

int Entidade::get_passos_desde_cura() const {
    return relogio_passos - passo_da_cura;
}

int Entidade::get_ultima_cura() const {
    return ultima_cura;
}

int Entidade::get_passos_desde_ganho() const {
    return relogio_passos - passo_do_ganho;
}

int Entidade::get_ultimo_ganho() const {
    return ultimo_ganho;
}

void Entidade::registrar_cura(int valor) {
    ultima_cura = (passo_da_cura == relogio_passos) ? ultima_cura + valor : valor;
    passo_da_cura = relogio_passos;
}

void Entidade::registrar_ganho(int valor) {
    ultimo_ganho = (passo_do_ganho == relogio_passos) ? ultimo_ganho + valor : valor;
    passo_do_ganho = relogio_passos;
}

// Marca que a entidade acabou de executar a sua acao (so para o efeito visual).
// Ex.: o monitor ao curar.
void Entidade::registrar_acao() {
    passo_da_acao = relogio_passos;
}

int Entidade::get_passos_desde_acao() const {
    return relogio_passos - passo_da_acao;
}