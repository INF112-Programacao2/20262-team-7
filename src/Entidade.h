#ifndef ENTIDADE_H
#define ENTIDADE_H
#include <string>
#include <iostream>

class Tabuleiro;
class Economia;
class Nucleo;

class Entidade {
protected:
  int linha;
  double coluna; // double porque os inimigos andam aos poucos
  int vida;
  int vida_maxima;

  // Efeito visual de dano (flash + número). Medido em ciclos do jogo.
  int passo_do_dano;  // valor do relógio quando levou dano pela última vez
  int ultimo_dano;    // quanto de vida perdeu nesse golpe

  static int relogio_passos; // conta os ciclos do jogo

public:
  Entidade(int _linha, double _coluna, int vidaMaxima);
  virtual ~Entidade();

  // Chamado a cada passo de tempo. Cada subclasse age do seu jeito.
  virtual void atualizar(Tabuleiro& tabuleiro, Economia& economia, Nucleo& nucleo) = 0;

  // Metodo virtual puro
  virtual std::string get_nome() const = 0;

  void receber_dano(int dano);
  bool esta_viva();
  int get_linha();
  double get_coluna();
  void set_posicao(int _linha, double _coluna);
  int get_vida();
  int get_vida_maxima();

  // Chamar UMA vez no começo de cada ciclo (Partida::executarCiclo)
  static void avancar_relogio() { ++relogio_passos; }

  // 0 = levou dano neste ciclo; valor grande = nunca ou faz tempo (so para animacao)
  int get_passos_desde_dano() const { return relogio_passos - passo_do_dano; }
  // Quanto de vida perdeu no ultimo golpe sofrido
  int get_ultimo_dano() const { return ultimo_dano; }
};

#endif