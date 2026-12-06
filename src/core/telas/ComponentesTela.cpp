#include "core/telas/ComponentesTela.h"
#include "core/interface.h"
#include "core/mapa.h"
#include <algorithm>
#include <cmath>

namespace {
    const sf::Color AMARELO(255, 220, 60);
    const sf::Color AZUL_PAINEL(36, 36, 94);
    const sf::Color AZUL_DESTAQUE(58, 58, 138);
    const sf::Color ROXO(88, 88, 176);
    const sf::Color AZUL_ESCURO(20, 20, 50); // contorno 

    constexpr unsigned TAMANHO_TEXTO_BOTAO = 11; 

    // Centraliza o texto no ponto (arredondado, para a fonte pixelada não borrar)
    void centralizar(sf::Text& t, sf::Vector2f centro) {
        const sf::FloatRect b = t.getLocalBounds();
        t.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
        t.setPosition({std::round(centro.x), std::round(centro.y)});
    }

    constexpr float TAMANHO_AVISO = 60.f;
}

ComponentesTela::ComponentesTela() {
    const std::string arquivo = Interface::DIR_FONTES + "PressStart2P-Regular.ttf";
    if (!m_fonte.openFromFile(arquivo)) {
        throw ImagemNaoEncontradaException(arquivo);
    }
    m_fonte.setSmooth(false);

    const std::string aviso = Mapa::DIR_IMAGENS + "aviso.png";
    if (!m_aviso.loadFromFile(aviso)) {
        throw ImagemNaoEncontradaException(aviso);
    }
}

void ComponentesTela::painel(sf::RenderWindow& janela, sf::FloatRect area) {
    // Borda externa amarela (espessura negativa = para dentro, não muda a área)
    sf::RectangleShape externo(area.size);
    externo.setPosition(area.position);
    externo.setFillColor(AZUL_PAINEL);
    externo.setOutlineColor(AMARELO);
    externo.setOutlineThickness(-2.f);
    janela.draw(externo);

    // Linha interna roxa
    sf::RectangleShape interno({area.size.x - 12.f, area.size.y - 12.f});
    interno.setPosition({area.position.x + 6.f, area.position.y + 6.f});
    interno.setFillColor(sf::Color::Transparent);
    interno.setOutlineColor(ROXO);
    interno.setOutlineThickness(-2.f);
    janela.draw(interno);
}

void ComponentesTela::botaoTecla(sf::RenderWindow& janela, sf::FloatRect area, const std::string& tecla,
                                 const std::string& texto, bool destacado) {
    // Sombra
    sf::RectangleShape sombra(area.size);
    sombra.setPosition({area.position.x + 2.f, area.position.y + 3.f});
    sombra.setFillColor(sf::Color(0, 0, 0, 110));
    janela.draw(sombra);

    sf::RectangleShape fundo(area.size);
    fundo.setPosition(area.position);
    fundo.setFillColor(destacado ? AZUL_DESTAQUE : AZUL_PAINEL);
    fundo.setOutlineColor(destacado ? AMARELO : sf::Color(235, 235, 255));
    fundo.setOutlineThickness(-2.f);
    janela.draw(fundo);

    const sf::Color corTexto = destacado ? AMARELO : sf::Color::White;
    const float lado = area.size.y - 14.f;

    // Etiqueta da tecla (quadrado à esquerda)
    if (!tecla.empty()) {
        sf::RectangleShape etiqueta({lado, lado});
        etiqueta.setPosition({area.position.x + 7.f, area.position.y + 7.f});
        etiqueta.setFillColor(AZUL_PAINEL);
        etiqueta.setOutlineColor(ROXO);
        etiqueta.setOutlineThickness(-2.f);
        janela.draw(etiqueta);

        sf::Text t(m_fonte, sf::String::fromUtf8(tecla.begin(), tecla.end()), TAMANHO_TEXTO_BOTAO);
        t.setFillColor(corTexto);
        centralizar(t, {area.position.x + 7.f + lado / 2.f, area.position.y + area.size.y / 2.f});
        janela.draw(t);
    }

    // Texto no centro do botão; se encostaria na etiqueta, é empurrado para a direita
    sf::Text t(m_fonte, sf::String::fromUtf8(texto.begin(), texto.end()), TAMANHO_TEXTO_BOTAO);
    t.setFillColor(corTexto);
    float cx = area.position.x + area.size.x / 2.f;
    if (!tecla.empty()) {
        cx = std::max(cx, area.position.x + 7.f + lado + 8.f + t.getLocalBounds().size.x / 2.f);
    }
    centralizar(t, {cx, area.position.y + area.size.y / 2.f});
    janela.draw(t);
}

void ComponentesTela::titulo(sf::RenderWindow& janela, const std::string& texto, unsigned tamanho,
                             sf::Vector2f centro, sf::Color cor) {
    sf::Text t(m_fonte, sf::String::fromUtf8(texto.begin(), texto.end()), tamanho);
    t.setFillColor(cor);
    t.setOutlineColor(AZUL_ESCURO);
    t.setOutlineThickness(3.f);
    centralizar(t, centro);
    janela.draw(t);
}

void ComponentesTela::iconeAviso(sf::RenderWindow& janela, sf::Vector2f c) {
    const sf::Vector2u t = m_aviso.getSize();
    const float escala = TAMANHO_AVISO / static_cast<float>(t.x);

    sf::Sprite sprite(m_aviso);
    sprite.setScale({escala, escala});
    sprite.setOrigin({t.x / 2.f, t.y / 2.f});
    sprite.setPosition({std::round(c.x), std::round(c.y)});
    janela.draw(sprite);
}