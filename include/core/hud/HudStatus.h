#ifndef HUD_STATUS_H
#define HUD_STATUS_H

#include <SFML/Graphics.hpp>
#include "core/hud/EstiloHud.h"

class Partida;

class HudStatus
{
public:
    explicit HudStatus(EstiloHud &estilo) : m_estilo(estilo) {}

    // Painel "ONDA 1/3" com a barra de segmentos
    void desenharOnda(sf::RenderWindow &janela, int ondaAtual, int totalOndas);

    // Painel de vida do núcleo + saldo de fichas
    void desenharNucleoESaldo(sf::RenderWindow &janela, Partida &partida);

private:
    EstiloHud &m_estilo;
};

#endif