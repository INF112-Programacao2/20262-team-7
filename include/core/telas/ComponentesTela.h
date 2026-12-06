#ifndef COMPONENTESTELA
#define COMPONENTESTELA
#include <SFML/Graphics.hpp>
#include <cstdint>
#include <string>
#include "core/mapa.h"

// Peças visuais compartilhadas pelas telas (painel, botão com tecla, título, aviso)
class ComponentesTela {
    public:
        ComponentesTela(); // carrega a fonte; lança ImagemNaoEncontradaException se faltar

        void painel(sf::RenderWindow& janela, sf::FloatRect area);
        void botaoTecla(sf::RenderWindow& janela, sf::FloatRect area, const std::string& tecla,
                        const std::string& texto, bool destacado);
        void titulo(sf::RenderWindow& janela, const std::string& texto, unsigned tamanho,
                    sf::Vector2f centro, sf::Color cor = sf::Color(255, 220, 60));
        void iconeAviso(sf::RenderWindow& janela, sf::Vector2f centro);

    private:
        sf::Font m_fonte; // PressStart2P (títulos e botões)
        sf::Texture m_aviso;  // assets/imagens/aviso.png
};

#endif