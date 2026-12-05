#ifndef HUD_BOTOES_H
#define HUD_BOTOES_H

#include <SFML/Graphics.hpp>
#include "core/hud/EstiloHud.h"

enum class AcaoHud
{
    Nenhuma,
    Pausar,
    Ajuda,
    Reiniciar,
    Sair
};

// Grade 2x2 de botões no canto direito (P, H / R, S)
class HudBotoes
{
public:
    static constexpr int TOTAL = 4;

    explicit HudBotoes(EstiloHud &estilo) : m_estilo(estilo) {}

    // 'pausado' deixa o botão de pausa em destaque
    void desenhar(sf::RenderWindow &janela, bool pausado);

    // Clique do mouse (coordenadas do JOGO)
    AcaoHud clique(sf::Vector2f pos) const;

    // Atalho de teclado (P, H, R, S)
    AcaoHud tecla(sf::Keyboard::Key tecla) const;

    static sf::FloatRect area(int indice);

private:
    EstiloHud &m_estilo;
};

#endif