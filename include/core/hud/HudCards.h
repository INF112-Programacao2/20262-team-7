#ifndef HUD_CARDS_H
#define HUD_CARDS_H

#include <SFML/Graphics.hpp>
#include <map>
#include <string>
#include <vector>
#include "core/hud/EstiloHud.h"

// Cards de compra dos defensores, com a tecla de atalho (1-4) embaixo de cada um
class HudCards
{
public:
    static constexpr int MAX_CARDS = 4;

    explicit HudCards(EstiloHud &estilo) : m_estilo(estilo) {}

    void desenhar(sf::RenderWindow &janela, const std::vector<std::string> &disponiveis,
                  const std::string &selecionado, int saldo);

    // Clique do mouse (coordenadas do JOGO). true se acertou um card.
    bool selecionarPorClique(sf::Vector2f pos, const std::vector<std::string> &disponiveis,
                             std::string &selecionado) const;

    // Teclas 1-4 (linha de cima e numpad). true se selecionou algum.
    bool selecionarPorTecla(sf::Keyboard::Key tecla, const std::vector<std::string> &disponiveis,
                            std::string &selecionado) const;

    // Card em si, em coordenadas do JOGO
    static sf::FloatRect areaCard(int indice);

    // Card + etiqueta da tecla (área clicável)
    static sf::FloatRect areaClique(int indice);

    static std::string imagemDoDefensor(const std::string &id);

private:
    int custoDoDefensor(const std::string &id);

    EstiloHud &m_estilo;
    std::map<std::string, int> m_custos; // cache: id -> custo (-1 = desconhecido)
};

#endif