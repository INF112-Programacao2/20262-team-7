#include "Tabuleiro.h"
#include "Inimigo.h"
#include "FabricaDeEntidades.h"
#include "ControlarPartida/Partida.h"
#include "ControlarPartida/Economia.h"
#include "ControlarPartida/Nucleo.h"
#include "ControlarPartida/GerenciadorDeOndas.h"
#include "ControlarPartida/Estado/EstadoNaoIniciada.h"
#include "ControlarPartida/Estado/EstadoEmAndamento.h"
#include "ControlarPartida/Estado/EstadoPausada.h"
#include "ControlarPartida/Estado/EstadoVitoria.h"
#include "ControlarPartida/Estado/EstadoDerrota.h"
#include <iostream>
#include <cassert>
#include <cmath>
#include <stdexcept>

// Verdadeiro se a partida está no estado T
template <typename T>
bool esta_em(const Partida& partida) {
  return dynamic_cast<T*>(partida.getEstado()) != nullptr;
}

// Roda ciclos até a partida sair do estado "em andamento" (ou até o limite)
void rodar_ate_o_fim(Partida& partida) {
  for (int i = 0; i < 5000 && partida.estaEmAndamento(); i++)
    partida.executarCiclo();
}

bool quase_igual(float a, float b) {
  return std::fabs(a - b) < 0.001f;
}

// Fase de 1 linha com 1 prova na onda 1 e 2 provas na onda 2
Fase criar_fase(int vida_nucleo, int saldo) {
  ConfigOnda onda1 = {{ {"prova_surpresa", 1, 1} }};
  ConfigOnda onda2 = {{ {"prova_surpresa", 2, 10} }};
  return Fase("Teste", "facil", 1, 9, saldo, vida_nucleo, {"estudante"}, {onda1, onda2});
}

void testar_estados() {
  Partida p(criar_fase(100, 0));
  assert(esta_em<EstadoNaoIniciada>(p));

  p.pausarPartida();
  p.retomarPartida();
  p.finalizarPartida();
  assert(esta_em<EstadoNaoIniciada>(p)); // ações inválidas são ignoradas

  p.iniciarPartida();
  assert(esta_em<EstadoEmAndamento>(p));
  p.pausarPartida();
  assert(esta_em<EstadoPausada>(p));
  p.iniciarPartida();
  assert(esta_em<EstadoPausada>(p));
  p.retomarPartida();
  assert(esta_em<EstadoEmAndamento>(p));
  p.finalizarPartida();
  assert(esta_em<EstadoDerrota>(p));

  p.iniciarPartida();
  p.pausarPartida();
  p.retomarPartida();
  assert(esta_em<EstadoDerrota>(p)); // estado final

  Partida q(criar_fase(100, 0));
  q.iniciarPartida();
  q.declararVitoria();
  assert(esta_em<EstadoVitoria>(q));
  q.finalizarPartida();
  assert(esta_em<EstadoVitoria>(q)); // estado final
  std::cout << "ok: estados\n";
}

void testar_tempo_e_pausa() {
  Partida p(criar_fase(100, 0));

  for (int i = 0; i < 10; i++) p.executarCiclo();
  assert(quase_igual(p.getTempoDecorrido(), 0.0f)); // não iniciada: nada avança
  assert(!p.getTabuleiro().tem_inimigos());

  p.iniciarPartida();
  for (int i = 0; i < 10; i++) p.executarCiclo();
  assert(quase_igual(p.getTempoDecorrido(), 1.0f)); // 10 passos de 0,1 s
  assert(p.getTabuleiro().tem_inimigos());          // a onda 1 já entrou

  // A pausa congela o tempo e os inimigos
  p.pausarPartida();
  double coluna = p.getTabuleiro().get_inimigos_na_linha(0)[0]->get_coluna();
  for (int i = 0; i < 10; i++) p.executarCiclo();
  assert(quase_igual(p.getTempoDecorrido(), 1.0f));
  assert(p.getTabuleiro().get_inimigos_na_linha(0)[0]->get_coluna() == coluna);

  // Ao retomar, continua do mesmo ponto
  p.retomarPartida();
  p.executarCiclo();
  assert(quase_igual(p.getTempoDecorrido(), 1.1f));
  assert(p.getTabuleiro().get_inimigos_na_linha(0)[0]->get_coluna() < coluna);
  std::cout << "ok: tempo e pausa\n";
}

void testar_derrota() {
  Partida p(criar_fase(1, 0)); // núcleo com 1 de vida e nenhum defensor
  p.iniciarPartida();
  rodar_ate_o_fim(p);
  assert(esta_em<EstadoDerrota>(p));
  assert(!p.getNucleo().estaVivo());
  assert(p.getTempoDecorrido() > 0.0f);
  std::cout << "ok: derrota quando o núcleo é destruído\n";
}

void testar_vitoria() {
  Partida p(criar_fase(100, 0));
  for (int coluna = 1; coluna <= 3; coluna++)
    p.getTabuleiro().validar_e_posicionar(FabricaDeEntidades::criar_defensor("estudante"), 0, coluna);

  p.iniciarPartida();
  rodar_ate_o_fim(p);
  assert(esta_em<EstadoVitoria>(p));
  assert(p.getNucleo().estaVivo());
  assert(p.getGerenciadorDeOndas().getOndaAtual() == 2); // passou pelas duas ondas
  assert(!p.getTabuleiro().tem_inimigos());
  std::cout << "ok: vitória ao superar a última onda\n";
}

void testar_reiniciar() {
  Partida p(criar_fase(1, 30));
  p.getTabuleiro().validar_e_posicionar(FabricaDeEntidades::criar_defensor("estudante"), 0, 1);
  p.iniciarPartida();
  rodar_ate_o_fim(p);
  p.getEconomia().adicionarSaldo(50);
  assert(esta_em<EstadoDerrota>(p));

  p.reiniciarPartida();
  assert(esta_em<EstadoNaoIniciada>(p));
  assert(quase_igual(p.getTempoDecorrido(), 0.0f));
  assert(p.getEconomia().getSaldo() == 30);
  assert(p.getNucleo().getVidaAtual() == 1 && p.getNucleo().estaVivo());
  assert(p.getGerenciadorDeOndas().getOndaAtual() == 1);
  assert(!p.getTabuleiro().tem_inimigos());
  assert(p.getTabuleiro().get_defensor(0, 1) == nullptr); // o tabuleiro volta vazio

  // Depois de reiniciar, dá para jogar de novo
  p.iniciarPartida();
  assert(esta_em<EstadoEmAndamento>(p));
  p.executarCiclo();
  assert(p.getTabuleiro().tem_inimigos());
  std::cout << "ok: reiniciar\n";
}
// Reiniciar usa a mesma semente: os inimigos nascem nas mesmas linhas de antes
void testar_reiniciar_repete_sorteio() {
  ConfigOnda onda = {{ {"prova_surpresa", 20, 1} }};
  Fase fase("Sorteio", "facil", 5, 9, 0, 100, {}, {onda}, 3);
  Partida p(fase);

  p.iniciarPartida();
  for (int i = 0; i < 20; i++) p.executarCiclo();
  int antes[5];
  for (int l = 0; l < 5; l++)
    antes[l] = (int)p.getTabuleiro().get_inimigos_na_linha(l).size();

  p.reiniciarPartida();
  p.iniciarPartida();
  for (int i = 0; i < 20; i++) p.executarCiclo();
  for (int l = 0; l < 5; l++)
    assert((int)p.getTabuleiro().get_inimigos_na_linha(l).size() == antes[l]);
  std::cout << "ok: reiniciar repete o sorteio das linhas\n";
}
void testar_fase_invalida() {
  Fase sem_linhas("Vazia", "facil", 0, 9, 0, 10, {}, {});
  try {
    Partida p(sem_linhas);
    assert(false);
  } catch (const std::invalid_argument& e) {
    std::cout << "ok: " << e.what() << '\n';
  }
}

int main(void) {
  testar_estados();
  testar_tempo_e_pausa();
  testar_derrota();
  testar_vitoria();
  testar_reiniciar();
  testar_reiniciar_repete_sorteio();
  testar_fase_invalida();
  std::cout << "Todos os testes da Partida passaram.\n";
}
