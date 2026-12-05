#include "core/telas/TelaJogo.h"
#include "core/telas/GerenciadorDeTelas.h"
#include "core/interface.h"
#include "ControlarPartida/Partida.h"
#include "ControlarPartida/Economia.h"
#include "Tabuleiro.h"
#include "Defensor.h"
#include "FabricaDeEntidades.h"
#include "ControlarPartida/GerenciadorDeOndas.h"

#include <string>
#include <algorithm>
#include <cmath>
#include <iostream>

void TelaJogo::atualizar(float dt) {
    Partida* partida = m_gerenciador.getPartida();
    if (!partida) return;

    m_acumulador += dt;
    while (m_acumulador >= PASSO_DE_TEMPO) {
        partida->executarCiclo();
        m_acumulador -= PASSO_DE_TEMPO;
    }

    // Onda nova: mostra o aviso por alguns segundos
    const int onda = partida->getGerenciadorDeOndas().getOndaAtual();
    if (onda != m_ultimaOnda) {
        m_ultimaOnda = onda;
        m_tempoAvisoOnda = DURACAO_AVISO_ONDA;
    }
    if (m_tempoAvisoOnda > 0.f) {
        m_tempoAvisoOnda -= dt;
    }

    // A derrota vem primeiro, igual na Partida
    if (partida->perdeu()) {
        m_gerenciador.mudarEstado(Estado::Derrota);
    } else if (partida->venceu()) {
        m_gerenciador.mudarEstado(Estado::Vitoria);
    }
}

void TelaJogo::desenhar(sf::RenderWindow& janela, sf::Vector2f /*mouse*/) {
    Partida* partida = m_gerenciador.getPartida();
    if(!partida) return;

    GerenciadorDeOndas& ondas = partida->getGerenciadorDeOndas();

    m_interface.desenharTabuleiro(janela, partida->getTabuleiro());

    // HUD
    m_interface.status().desenharOnda(janela, ondas.getOndaAtual(), ondas.getTotalOndas());
    m_interface.status().desenharNucleoESaldo(janela, *partida);
    m_interface.cards().desenhar(janela, partida->getFase().getDefensoresDisponiveis(), m_selecionado, partida->getEconomia().getSaldo());
    m_interface.botoes().desenhar(janela, false); // esta tela nunca está pausada: pausa é outro Estado

    // Aviso quando uma onda nova começa
    if (m_tempoAvisoOnda > 0.f) {
        m_interface.desenharAvisoOnda(janela, "Onda " + std::to_string(ondas.getOndaAtual()) + " chegando!");
    }

    // Se o jogador estiver arrastando um card do HUD, desenha o defensor preso ao mouse e pinta a célula de destino
    if(m_arrastando){
        int linha =0, coluna=0;
        const bool temCelula = celulaEm(m_posMouse, linha, coluna);
        m_interface.desenharArrasto(janela, m_selecionado, m_posMouse, temCelula, linha, coluna, temCelula && podePosicionar(linha, coluna));
    }
}

void TelaJogo::tratarClique(sf::Vector2f pos) {
    Partida* partida = m_gerenciador.getPartida();
    if(!partida) return;

    // Botões do HUD (pausa, ajuda, reiniciar, sair)
    const AcaoHud acao = m_interface.botoes().clique(pos);
    if (acao != AcaoHud::Nenhuma) {
        executarAcao(acao);
        return;
    }

    const auto& disponiveis = partida->getFase().getDefensoresDisponiveis();

    // Se clicou em algum card do HUD, seleciona o card e começa a arrastar
    if(m_interface.cards().selecionarPorClique(pos, disponiveis, m_selecionado)){
        m_arrastando = true;
        m_posMouse = pos;
        return;
    }

    // Se clicou no tabuleiro, tenta posicionar o defensor selecionado
    posicionarSelecionado(pos);
}

void TelaJogo::tratarTecla(sf::Keyboard::Key tecla) {
    if(tecla==sf::Keyboard::Key::Escape || tecla==sf::Keyboard::Key::Space){
        m_gerenciador.mudarEstado(Estado::Pausado);
        return;
    }

    // Teclas 1-4: seleciona o card
    Partida* partida = m_gerenciador.getPartida();
    if(partida && m_interface.cards().selecionarPorTecla(tecla, partida->getFase().getDefensoresDisponiveis(), m_selecionado)){
        std::cout << "[selecionado] " << m_selecionado << "\n";
        return;
    }

    // P, H, R, S: botões do HUD
    executarAcao(m_interface.botoes().tecla(tecla));
}

void TelaJogo::tratarCliqueDireito() {
    m_selecionado.clear();
    m_arrastando = false;
}

void TelaJogo::tratarSoltar(sf::Vector2f pos) {
    if(!m_arrastando) return;
    m_arrastando = false;

    if(!m_gerenciador.getPartida()) return;

    if (pos.y < Mapa::LINHAS_HUD * Mapa::TAMANHO_TILE) return;

    posicionarSelecionado(pos);
    m_selecionado.clear();
}

bool TelaJogo::celulaEm(sf::Vector2f pos, int& linha, int& coluna) const {
    linha = static_cast<int>(std::floor(pos.y / Mapa::TAMANHO_TILE)) - Mapa::LINHAS_HUD;
    coluna = static_cast<int>(std::floor(pos.x / Mapa::TAMANHO_TILE)) - Mapa::COLUNA_INICIO_JOGO;

    Partida* partida = m_gerenciador.getPartida();
    return partida && partida->getTabuleiro().posicao_valida(linha, coluna);
}

bool TelaJogo::podePosicionar(int linha, int coluna) {
    Partida* partida = m_gerenciador.getPartida();
    if(!partida || m_selecionado.empty()) return false;

    Tabuleiro& tabuleiro = partida->getTabuleiro();
    if(!tabuleiro.posicao_valida(linha, coluna) || tabuleiro.get_defensor(linha, coluna)) return false;

    try{
        Defensor* d = FabricaDeEntidades::criar_defensor(m_selecionado);
        const int custo = d->get_custo();
        delete d;
        return partida->getEconomia().getSaldo() >= custo;
    } catch (const std::exception&) {
        return false; // id desconhecido
    }
}

bool TelaJogo::posicionarSelecionado(sf::Vector2f pos) {
    Partida* partida = m_gerenciador.getPartida();
    if(!partida || m_selecionado.empty()) return false;

    int linha=0, coluna=0;
    if(!celulaEm(pos, linha, coluna)) return false;

    Tabuleiro& tabuleiro = partida->getTabuleiro();
    if(tabuleiro.get_defensor(linha, coluna)) {
        std::cout << "[aviso] celula ocupada\n";
        return false;
    }

    Economia& economia = partida->getEconomia();
    Defensor* novo = nullptr;
    bool posicionado = false;
    try {
        novo=FabricaDeEntidades::criar_defensor(m_selecionado);
        const int custo = novo->get_custo();

        if(economia.getSaldo()<custo){
            delete novo;
            std::cout << "[aviso] saldo insuficiente (" << economia.getSaldo()
          << " < " << custo << ")\n";
            return false;
        }

        tabuleiro.validar_e_posicionar(novo, linha, coluna);
        posicionado = true;
        economia.removerSaldo(custo);
        std::cout << "[posicionado] " << m_selecionado << " em (" << linha << ", " << coluna << ")\n";
    } catch (const std::exception& e) {
        if (novo && !posicionado) delete novo;
        std::cout << "[aviso] " << e.what() << "\n";
    }
    return posicionado;

}

void TelaJogo::executarAcao(AcaoHud acao) {
    switch (acao) {
    case AcaoHud::Pausar:
        m_gerenciador.mudarEstado(Estado::Pausado);
        break;
    case AcaoHud::Ajuda:
        std::cout << "[HUD] ajuda (ainda nao implementado)\n"; 
        break;
    case AcaoHud::Reiniciar:
        m_gerenciador.reiniciarPartida(); // alterar (pedir confirmação)
        break;
    case AcaoHud::Sair:
        m_gerenciador.mudarEstado(Estado::Inicial); // alterar (pedir confirmação)
        break;
    default:
        break;
    }
}