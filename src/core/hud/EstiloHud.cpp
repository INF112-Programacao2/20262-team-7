#include "core/hud/EstiloHud.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include "core/interface.h" // TODO: ajuste para o header onde ImagemNaoEncontradaException está declarada

EstiloHud::EstiloHud(const std::string &dirImagens, const std::string &dirFontes)
    : m_dirImagens(dirImagens)
{
    const std::string titulo = dirFontes + "PixelifySans-Bold.ttf";
    if (!m_fonteTitulo.openFromFile(titulo))
        throw ImagemNaoEncontradaException(titulo);

    const std::string numeros = dirFontes + "PressStart2P-Regular.ttf";
    if (!m_fonteNumeros.openFromFile(numeros))
        throw ImagemNaoEncontradaException(numeros);
    m_fonteNumeros.setSmooth(false);
}

const sf::Texture &EstiloHud::textura(const std::string &arquivo)
{
    auto it = m_texturas.find(arquivo);
    if (it != m_texturas.end())
        return it->second;

    const std::string caminho = m_dirImagens + arquivo;
    sf::Texture tex;
    if (!tex.loadFromFile(caminho))
        throw ImagemNaoEncontradaException(caminho);

    tex.setSmooth(false); // pixel art
    std::cout << "[OK] " << arquivo << " carregada com sucesso!" << std::endl;
    return m_texturas.emplace(arquivo, std::move(tex)).first->second;
}

void EstiloHud::desenharImagem(sf::RenderWindow &janela, const std::string &arquivo,
                               float x, float y, float tamanho,
                               std::uint8_t opacidade, sf::Color cor)
{
    const sf::Texture &tex = textura(arquivo);
    sf::Sprite sprite(tex);

    const sf::Vector2u t = tex.getSize();
    const float escala = tamanho / static_cast<float>(std::max(t.x, t.y));
    sprite.setScale({escala, escala});
    sprite.setOrigin({t.x / 2.f, t.y / 2.f});
    sprite.setPosition({x, y});
    sprite.setColor(sf::Color(cor.r, cor.g, cor.b, opacidade));
    janela.draw(sprite);
}

void EstiloHud::desenharPainel(sf::RenderWindow &janela, sf::FloatRect area,
                               sf::Color fundo, sf::Color borda, float espessura)
{
    sf::RectangleShape r(area.size);
    r.setPosition(area.position);
    r.setFillColor(fundo);
    r.setOutlineColor(borda);
    r.setOutlineThickness(-espessura); // negativo: borda por dentro, não vaza da área
    janela.draw(r);
}

float EstiloHud::escrever(sf::RenderWindow &janela, const std::string &texto, unsigned tamanho,
                          float x, float yCentro, sf::Color cor, float contorno, bool fonteNumeros)
{
    sf::Text t(fonteNumeros ? m_fonteNumeros : m_fonteTitulo, texto, tamanho);
    t.setFillColor(cor);
    t.setOutlineColor(sf::Color::Black);
    t.setOutlineThickness(contorno);

    const sf::FloatRect caixa = t.getLocalBounds();
    t.setOrigin({caixa.position.x, caixa.position.y + caixa.size.y / 2.f});
    t.setPosition({std::round(x), std::round(yCentro)});
    janela.draw(t);
    return caixa.size.x;
}

void EstiloHud::escreverCentralizado(sf::RenderWindow &janela, const std::string &texto, unsigned tamanho,
                                     sf::Vector2f centro, sf::Color cor, float contorno, bool fonteNumeros)
{
    sf::Text t(fonteNumeros ? m_fonteNumeros : m_fonteTitulo, texto, tamanho);
    t.setFillColor(cor);
    t.setOutlineColor(sf::Color::Black);
    t.setOutlineThickness(contorno);

    const sf::FloatRect b = t.getLocalBounds();
    t.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
    t.setPosition({std::round(centro.x), std::round(centro.y)});
    janela.draw(t);
}

float EstiloHud::larguraTexto(const std::string &texto, unsigned tamanho, bool fonteNumeros) const
{
    sf::Text t(fonteNumeros ? m_fonteNumeros : m_fonteTitulo, texto, tamanho);
    return t.getLocalBounds().size.x;
}

unsigned EstiloHud::fonteMultiploDe8(float px)
{
    return 8u * static_cast<unsigned>(std::max(1L, std::lround(px / 8.f)));
}