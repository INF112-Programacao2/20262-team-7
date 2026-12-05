#ifndef INTERFACE_H
#define INTERFACE_H

#include <SFML/Graphics.hpp>
#include <map>
#include <string>
#include <vector>
#include <cstdint>

#include "mapa.h"
#include "ImagemNaoEncontradaException.h"

class Tabuleiro; // da logica do jogo (src/Tabuleiro.h)
class Partida;   // controla a partida

// Desenha as imagens do jogo sobre o mapa
class Interface
{
public:
    Interface();

    // Teste 2: personagens parados em posicoes fixas
    void desenhar(sf::RenderWindow &janela);

    // Teste 3: desenha defensores, inimigos e projeteis do Tabuleiro
    void desenharTabuleiro(sf::RenderWindow &janela, const Tabuleiro &tabuleiro);

    void desenharHUD(sf::RenderWindow &janela, Partida &partida);

    static inline const std::string DIR_FONTES = "assets/fontes/";

    void desenharCardsHUD(sf::RenderWindow &janela, const std::vector<std::string> &disponiveis, const std::string &selecionado, int saldo);

    // Retorna true se clicou em algum card e atualiza 'selecionado'
    bool selecionarCardHUD(sf::Vector2f pos, const std::vector<std::string> &disponiveis, std::string &selecionado) const;

    // Tela inicial: título e botões. 'mouse' serve para destacar o botão sob o cursor
    void desenharMenu(sf::RenderWindow &janela, sf::Vector2f mouse);
    bool cliqueJogar(sf::Vector2f pos) const;
    bool cliqueSair(sf::Vector2f pos) const;
    // Tela de pause
    void desenharPause(sf::RenderWindow &janela, sf::Vector2f mouse);
    bool cliqueContinuar(sf::Vector2f pos) const;
    bool cliqueReiniciar(sf::Vector2f pos) const;
    bool cliqueMenuPrincipal(sf::Vector2f pos) const;

    // Arrastar e soltar: desenha o defensor "preso" ao mouse (pos, em coordenadas do jogo) e pinta a
    // célula de destino: verde se dá para posicionar ('pode'), vermelha se não.
    void desenharArrasto(sf::RenderWindow &janela, const std::string &id, sf::Vector2f pos,
                         bool temCelula, int linha, int coluna, bool pode);

    // Ferramentas de desenho usadas pelas telas
    void desenharBotao(sf::RenderWindow &janela, sf::FloatRect area, const std::string &texto, bool destacado);
    void desenharTextoCentralizado(sf::RenderWindow &janela, const std::string &texto, unsigned tamanho,
                                   sf::Vector2f centro, sf::Color cor, float contorno = 3.f);
    void desenharCamadaEscura(sf::RenderWindow &janela, std::uint8_t opacidade);

private:
    struct Personagem
    {
        std::string imagem; // arquivo em assets/imagens/
        int linha, coluna;  // celula do mapa onde fica
    };

    // Carrega a textura na primeira vez; lanca ImagemNaoEncontradaException se falhar
    const sf::Texture &textura(const std::string &arquivo);

    // Desenha a imagem centralizada no ponto (x, y), em pixels, ajustada ao tamanho de um tile
    void desenharImagem(sf::RenderWindow &janela, const std::string &arquivo, float x, float y, float tamanho = Mapa::TAMANHO_TILE, std::uint8_t opacidade = 255, sf::Color cor = sf::Color::White);
    int custoDoDefensor(const std::string &id);

    std::vector<Personagem> m_personagens;
    std::map<std::string, sf::Texture> m_texturas;
    std::map<std::string, int> m_custos;

    sf::Font m_fonte;
    sf::Font m_fonteNumeros;

    sf::FloatRect areaCard(int indice) const;

    sf::FloatRect areaBotaoJogar() const;
    sf::FloatRect areaBotaoSair() const;
    sf::FloatRect areaBotaoContinuar() const;
    sf::FloatRect areaBotaoReiniciar() const;
    sf::FloatRect areaBotaoMenuPrincipal() const;

    // Explosao e numero de dano quando um inimigo bate em um defensor
    void desenharDanosDosInimigos(sf::RenderWindow &janela, const Tabuleiro &tabuleiro);
};

#endif