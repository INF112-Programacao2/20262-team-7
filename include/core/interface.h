#ifndef INTERFACE_H
#define INTERFACE_H

#include <SFML/Graphics.hpp>
#include <map>
#include <string>
#include <vector>
#include "mapa.h"

// Desenha personagens parados em posicoes fixas do mapa (so para visualizar as imagens)
class Interface {
public:
    Interface();
    void desenhar(sf::RenderWindow& janela);

private:
    struct Personagem {
        std::string imagem; // arquivo em assets/imagens/
        int linha, coluna;  // celula do mapa onde fica
    };

    const sf::Texture* textura(const std::string& arquivo);

    std::vector<Personagem> m_personagens;
    std::map<std::string, sf::Texture> m_texturas;
};

#endif