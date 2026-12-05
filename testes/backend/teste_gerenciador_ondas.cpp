#include "Tabuleiro.h"
#include "Inimigo.h"
#include "FabricaDeEntidades.h"
#include "ControlarPartida/Fase.h"
#include "ControlarPartida/Economia.h"
#include "ControlarPartida/GerenciadorDeOndas.h"
#include <iostream>
#include <cassert>
#include <vector>
#include <stdexcept>

int contar_inimigos(Tabuleiro &tabuleiro)
{
  int total = 0;
  for (int l = 0; l < tabuleiro.get_linhas(); l++)
    total += (int)tabuleiro.get_inimigos_na_linha(l).size();
  return total;
}
// Devolve o primeiro inimigo que estiver no tabuleiro, em qualquer linha
// (a linha de cada inimigo é sorteada, então não dá para saber onde ele está)
Inimigo *primeiro_inimigo(Tabuleiro &tabuleiro)
{
  for (int l = 0; l < tabuleiro.get_linhas(); l++)
    if (!tabuleiro.get_inimigos_na_linha(l).empty())
      return tabuleiro.get_inimigos_na_linha(l)[0];
  return nullptr;
}
// Tira toda a vida dos inimigos e deixa o tabuleiro apagá-los
void derrotar_todos(Tabuleiro &tabuleiro, Economia &economia)
{
  for (int l = 0; l < tabuleiro.get_linhas(); l++)
    for (Inimigo *inimigo : tabuleiro.get_inimigos_na_linha(l))
      inimigo->receber_dano(inimigo->get_vida());
  tabuleiro.remover_destruidos(economia);
}
// Fase de 5 linhas com uma onda de 'quantidade' provas, uma por passo
Fase criar_fase_sorteio(int quantidade, unsigned int semente)
{
  ConfigOnda onda = {{{"prova_surpresa", quantidade, 1}}};
  return Fase("Sorteio", "facil", 5, 9, 0, 10, {}, {onda}, semente);
}

// Gera a onda inteira e devolve a linha em que cada inimigo nasceu, na ordem.
// Os inimigos não se movem aqui, então a linha que ganhou um inimigo a mais
// em cada passo é a linha sorteada.
std::vector<int> sortear_linhas(const Fase &fase, int quantidade)
{
  Tabuleiro tabuleiro(fase.getLinhas(), fase.getColunas());
  GerenciadorDeOndas ondas(fase);
  std::vector<int> linhas;
  for (int passo = 0; passo < quantidade; passo++)
  {
    int antes[5];
    for (int l = 0; l < 5; l++)
      antes[l] = (int)tabuleiro.get_inimigos_na_linha(l).size();
    ondas.gerarInimigos(tabuleiro);
    for (int l = 0; l < 5; l++)
      if ((int)tabuleiro.get_inimigos_na_linha(l).size() > antes[l])
        linhas.push_back(l);
  }
  return linhas;
}
int main(void)
{
  // Onda 1: 3 provas, uma a cada 5 passos. Onda 2: 2 prazos, um a cada 3 passos
  ConfigOnda onda1 = {{{"prova_surpresa", 3, 5}}};
  ConfigOnda onda2 = {{{"prazo_de_entrega", 2, 3}}};
  Fase fase("Teste", "facil", 2, 9, 100, 50, {"estudante"}, {onda1, onda2});

  Tabuleiro tabuleiro(2, 9);
  Economia economia(0);
  GerenciadorDeOndas ondas(fase);

  assert(ondas.getOndaAtual() == 1);
  assert(ondas.getTotalOndas() == 2);
  assert(!ondas.ondaTerminou(tabuleiro)); // ainda faltam inimigos entrarem

  // Onda 1. A chamada de número k trata o passo k-1 da onda
  ondas.gerarInimigos(tabuleiro); // passo 0
  assert(contar_inimigos(tabuleiro) == 1);
  for (int i = 0; i < 4; i++)
    ondas.gerarInimigos(tabuleiro); // passos 1 a 4
  assert(contar_inimigos(tabuleiro) == 1);
  ondas.gerarInimigos(tabuleiro); // passo 5
  assert(contar_inimigos(tabuleiro) == 2);
  for (int i = 0; i < 4; i++)
    ondas.gerarInimigos(tabuleiro); // passos 6 a 9
  assert(contar_inimigos(tabuleiro) == 2);
  ondas.gerarInimigos(tabuleiro); // passo 10
  assert(contar_inimigos(tabuleiro) == 3);

  // A linha é sorteada, mas sempre dentro do tabuleiro: o total das duas linhas é 3
  assert(tabuleiro.get_inimigos_na_linha(0).size() + tabuleiro.get_inimigos_na_linha(1).size() == 3);

  // Os inimigos nascem na primeira coluna fora do tabuleiro (à direita)
  assert(primeiro_inimigo(tabuleiro)->get_coluna() == 9);

  // Todos já entraram, mas a onda só termina quando eles forem derrotados
  assert(!ondas.ondaTerminou(tabuleiro));
  derrotar_todos(tabuleiro, economia);
  assert(ondas.ondaTerminou(tabuleiro));
  assert(!ondas.ultimaOndaTerminou(tabuleiro)); // ainda existe a onda 2
  std::cout << "ok: onda 1 completa\n";

  // Onda 2: os inimigos ficam mais resistentes
  ondas.aumentarDificuldade();
  assert(ondas.getOndaAtual() == 2);
  assert(!ondas.ondaTerminou(tabuleiro)); // os prazos ainda não entraram

  Inimigo *base = FabricaDeEntidades::criar_inimigo("prazo_de_entrega", 0, 9);
  int vida_base = base->get_vida_maxima();
  delete base;

  ondas.gerarInimigos(tabuleiro);
  assert(contar_inimigos(tabuleiro) == 1);
  Inimigo *reforcado = primeiro_inimigo(tabuleiro);
  assert(reforcado->get_vida_maxima() > vida_base);
  assert(reforcado->get_vida_maxima() == (int)(vida_base * 1.25));
  assert(reforcado->get_vida() == reforcado->get_vida_maxima());

  for (int i = 0; i < 3; i++)
    ondas.gerarInimigos(tabuleiro); // passo 3: segundo prazo
  assert(contar_inimigos(tabuleiro) == 2);
  derrotar_todos(tabuleiro, economia);
  assert(ondas.ultimaOndaTerminou(tabuleiro));

  // Na última onda, aumentar a dificuldade não faz nada
  ondas.aumentarDificuldade();
  assert(ondas.getOndaAtual() == 2);
  std::cout << "ok: onda 2 completa e última onda terminou\n";

  // Tipo de inimigo desconhecido: a exceção sobe e nada entra no tabuleiro
  ConfigOnda ruim = {{{"dragao", 1, 1}}};
  Fase fase_ruim("Ruim", "facil", 2, 9, 0, 10, {}, {ruim});
  GerenciadorDeOndas ondas_ruim(fase_ruim);
  Tabuleiro tabuleiro_ruim(2, 9);
  try
  {
    ondas_ruim.gerarInimigos(tabuleiro_ruim);
    assert(false);
  }
  catch (const std::invalid_argument &e)
  {
    std::cout << "ok: " << e.what() << '\n';
  }
  assert(contar_inimigos(tabuleiro_ruim) == 0);

  // Fase sem linhas é recusada
  Fase fase_sem_linhas("Vazia", "facil", 0, 9, 0, 10, {}, {});
  try
  {
    GerenciadorDeOndas invalido(fase_sem_linhas);
    assert(false);
  }
  catch (const std::invalid_argument &e)
  {
    std::cout << "ok: " << e.what() << '\n';
  }
  // Sorteio da linha: a mesma semente repete a mesma sequência de linhas
  std::vector<int> primeira = sortear_linhas(criar_fase_sorteio(100, 7), 100);
  std::vector<int> segunda = sortear_linhas(criar_fase_sorteio(100, 7), 100);
  assert(primeira.size() == 100);
  assert(primeira == segunda);

  // Todas as linhas são usadas, e nenhuma fora do tabuleiro
  int usos[5] = {0, 0, 0, 0, 0};
  for (int linha : primeira)
  {
    assert(linha >= 0 && linha < 5);
    usos[linha]++;
  }
  for (int l = 0; l < 5; l++)
    assert(usos[l] > 0);

  // Sementes diferentes dão sequências diferentes (com 100 inimigos, é praticamente certo)
  std::vector<int> outra = sortear_linhas(criar_fase_sorteio(100, 8), 100);
  assert(primeira != outra);
  std::cout << "ok: sorteio de linhas com semente\n";
  std::cout << "Todos os testes do GerenciadorDeOndas passaram.\n";
}
