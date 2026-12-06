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

  // Efeitos visuais (dano, cura, ganho de fichas). Medidos em ciclos do jogo.
  // Dano sofrido
  int passo_do_dano;
  int ultimo_dano;

  // Vida recuperada
  int passo_da_cura;
  int ultima_cura;

  // Fichas geradas (cozinheiro)
  int passo_do_ganho;
  int ultimo_ganho;

  // Acao executada (ex.: o monitor curou). Sem valor, so o momento.
  int passo_da_acao;

  // Conta os ciclos do jogo
  static int relogio_passos;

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

  // Chamar UMA vez no comeco de cada ciclo (Partida::executarCiclo)
  static void avancar_relogio();

  // 0 = aconteceu neste ciclo; valor grande = nunca ou faz tempo (so para animacao)
  int get_passos_desde_dano() const;
  int get_ultimo_dano() const;
  int get_passos_desde_cura() const;
  int get_ultima_cura() const;
  int get_passos_desde_ganho() const;
  int get_ultimo_ganho() const;
  int get_passos_desde_acao() const;

  // Chamados por quem gera o efeito (so para o efeito visual)
  void registrar_cura(int valor);
  void registrar_ganho(int valor);
  void registrar_acao();
};

#endif