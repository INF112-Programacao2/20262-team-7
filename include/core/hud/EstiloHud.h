#ifndef ESTILO_HUD_H
#define ESTILO_HUD_H

#include <SFML/Graphics.hpp>
#include <cstdint>
#include <map>
#include <string>

namespace CoresHud
{
    inline const sf::Color Painel(33, 36, 92);
    inline const sf::Color PainelAtivo(46, 50, 125);
    inline const sf::Color Borda(14, 14, 40);
    inline const sf::Color Ouro(255, 200, 40);
    inline const sf::Color Ficha(255, 225, 90);
    inline const sf::Color Texto(255, 255, 255);
    inline const sf::Color TextoApagado(60, 62, 120);
    inline const sf::Color Alerta(255, 90, 90);
    inline const sf::Color Ajuda(90, 200, 255);
    inline const sf::Color Fundo(14, 14, 40);
}

class EstiloHud
{
public:
    EstiloHud(const std::string &dirImagens, const std::string &dirFontes);

    const sf::Texture &textura(const std::string &arquivo);

    void desenharImagem(sf::RenderWindow &janela, const std::string &arquivo,
                        float x, float y, float tamanho,
                        std::uint8_t opacidade = 255, sf::Color cor = sf::Color::White);

    // Caixa com preenchimento e borda (a borda fica por dentro da área)
    void desenharPainel(sf::RenderWindow &janela, sf::FloatRect area,
                        sf::Color fundo, sf::Color borda, float espessura);

    // Borda esquerda em x, centralizado na vertical em yCentro. Devolve a largura ocupada.
    float escrever(sf::RenderWindow &janela, const std::string &texto, unsigned tamanho,
                   float x, float yCentro, sf::Color cor,
                   float contorno = 2.f, bool fonteNumeros = true);

    void escreverCentralizado(sf::RenderWindow &janela, const std::string &texto, unsigned tamanho,
                              sf::Vector2f centro, sf::Color cor,
                              float contorno = 2.f, bool fonteNumeros = true);

    float larguraTexto(const std::string &texto, unsigned tamanho, bool fonteNumeros = true) const;

    // Fonte pixel art fica nítida só em múltiplos de 8
    static unsigned fonteMultiploDe8(float px);

private:
    std::string m_dirImagens;
    sf::Font m_fonteTitulo;  // PixelifySans-Bold
    sf::Font m_fonteNumeros; // PressStart2P
    std::map<std::string, sf::Texture> m_texturas;
};

#endif