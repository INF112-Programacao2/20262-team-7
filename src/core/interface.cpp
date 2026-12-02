#include "core/interface.h"
#include <algorithm>
#include <iostream>

Interface::Interface() {
    // Defensores (linha 7)
    m_personagens.push_back({"aluno.png",      7,  6});
    m_personagens.push_back({"Professor.png",  7,  8});
    m_personagens.push_back({"Monitor.png",    7, 10});
    m_personagens.push_back({"cozinheiro.png", 7, 12});

    // Inimigos (linha 3)
    m_personagens.push_back({"prova_surpresa.png",   3,  7});
    m_personagens.push_back({"prazo_de_entrega.png", 3,  9});
    m_personagens.push_back({"reprovacao.png",       3, 11});

    // Nucleo (ultima linha jogavel, antes do lago)
    m_personagens.push_back({"nucleo.png", 10, 9});

    // Carrega as imagens uma unica vez (se alguma faltar, lanca excecao aqui)
    for (const Personagem& p : m_personagens) {
        textura(p.imagem);
    }
}

const sf::Texture& Interface::textura(const std::string& arquivo) {
    auto it = m_texturas.find(arquivo);
    if (it != m_texturas.end()) return it->second;

    const std::string caminho = "assets/imagens/" + arquivo;
    sf::Texture tex;
    if (!tex.loadFromFile(caminho)) {
        throw ImagemNaoEncontradaException(caminho);
    }
    tex.setSmooth(false); // pixel art
    std::cout << "[OK] " << arquivo << " carregada com sucesso!" << std::endl;
    return m_texturas.emplace(arquivo, std::move(tex)).first->second;
}

void Interface::desenhar(sf::RenderWindow& janela) {
    for (const Personagem& p : m_personagens) {
        const sf::Texture& tex = textura(p.imagem);

        sf::Sprite sprite(tex);

        // Ajusta a imagem (32x32 ou 96x96) para caber em um tile de 40x40
        sf::Vector2u t = tex.getSize();
        float escala = Mapa::TAMANHO_TILE / static_cast<float>(std::max(t.x, t.y));
        sprite.setScale({escala, escala});

        // Centraliza na celula
        sprite.setOrigin({t.x / 2.0f, t.y / 2.0f});
        sprite.setPosition({(p.coluna + 0.5f) * Mapa::TAMANHO_TILE,
                            (p.linha  + 0.5f) * Mapa::TAMANHO_TILE});

        janela.draw(sprite);
    }
}