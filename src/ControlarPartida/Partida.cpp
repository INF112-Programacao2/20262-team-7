#include "Partida.h"
#include "Estado/EstadoNaoIniciada.h"
#include "Estado/EstadoVitoria.h"
#include "Estado/EstadoDerrota.h"
#include "../Tabuleiro.h"
#include "Economia.h"
#include "Nucleo.h"
#include "Entidade.h"
#include "GerenciadorDeOndas.h"

Partida::Partida(const Fase& f)
    : fase(f), estadoAtual(nullptr), tempoDecorrido(0.0f),
      tabuleiro(nullptr), economia(nullptr), nucleo(nullptr), ondas(nullptr) {
    montar();
    estadoAtual = new EstadoNaoIniciada(this);
}

Partida::~Partida() {
    // A Partida é dona do estado atual e dos objetos da fase
    delete estadoAtual;
    estadoAtual = nullptr;
    liberar();
}

void Partida::montar() {
    // O GerenciadorDeOndas vem primeiro porque é o único que pode lançar exceção
    // (fase inválida): se falhar, ainda não há nada para apagar.
    ondas = new GerenciadorDeOndas(fase);
    tabuleiro = new Tabuleiro(fase.getLinhas(), fase.getColunas());
    economia = new Economia(fase.getSaldoInicial());
    nucleo = new Nucleo(fase.getVidaInicialNucleo());
    tempoDecorrido = 0.0f;
}

void Partida::liberar() {
    delete ondas;
    delete tabuleiro;
    delete economia;
    delete nucleo;
    ondas = nullptr;
    tabuleiro = nullptr;
    economia = nullptr;
    nucleo = nullptr;
}

void Partida::executarCiclo() {
    if (!estaEmAndamento()) {
        return;
    }

    Entidade::avancar_relogio();

    tempoDecorrido += PASSO_DE_TEMPO;
    ondas->gerarInimigos(*tabuleiro);
    tabuleiro->atualizar_entidades(*economia, *nucleo);
    tabuleiro->avancar_projeteis();
    tabuleiro->remover_destruidos(*economia);

    verificarFim();
}

void Partida::verificarFim() {
    // A derrota vem primeiro: se o último inimigo derrubou o núcleo, o jogador perdeu
    if (!nucleo->estaVivo()) {
        declararDerrota();
    } else if (ondas->ultimaOndaTerminou(*tabuleiro)) {
        declararVitoria();
    } else if (ondas->ondaTerminou(*tabuleiro)) {
        ondas->aumentarDificuldade();
    }
}

void Partida::setEstado(EstadoPartidaIF* estado) {
    if (estado == estadoAtual) {
        return;
    }
    delete estadoAtual;
    estadoAtual = estado;
}

EstadoPartidaIF* Partida::getEstado() const {
    return estadoAtual;
}

void Partida::iniciarPartida() {
    if (estadoAtual) {
        estadoAtual->iniciarPartida();
    }
}

void Partida::pausarPartida() {
    if (estadoAtual) {
        estadoAtual->pausarPartida();
    }
}

void Partida::retomarPartida() {
    if (estadoAtual) {
        estadoAtual->retomarPartida();
    }
}

void Partida::finalizarPartida() {
    if (estadoAtual) {
        estadoAtual->finalizarPartida();
    }
}

void Partida::reiniciarPartida() {
    liberar();
    montar();
    setEstado(new EstadoNaoIniciada(this));
}

bool Partida::estaEmAndamento() const {
    return estadoAtual != nullptr && estadoAtual->estaEmAndamento();
}

void Partida::declararVitoria() {
    setEstado(new EstadoVitoria(this));
}

void Partida::declararDerrota() {
    setEstado(new EstadoDerrota(this));
}

const Fase& Partida::getFase() const {
    return fase;
}

Tabuleiro& Partida::getTabuleiro() {
    return *tabuleiro;
}

Economia& Partida::getEconomia() {
    return *economia;
}

Nucleo& Partida::getNucleo() {
    return *nucleo;
}

GerenciadorDeOndas& Partida::getGerenciadorDeOndas() {
    return *ondas;
}

float Partida::getTempoDecorrido() const {
    return tempoDecorrido;
}

bool Partida::venceu() const {
    return dynamic_cast<EstadoVitoria*>(estadoAtual) != nullptr;
}

bool Partida::perdeu() const {
    return dynamic_cast<EstadoDerrota*>(estadoAtual) != nullptr;
}
