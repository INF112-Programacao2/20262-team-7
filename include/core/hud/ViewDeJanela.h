#ifndef VIEW_DE_JANELA_H
#define VIEW_DE_JANELA_H

#include <SFML/Graphics.hpp>

class ViewDeJanela
{
public:
    explicit ViewDeJanela(sf::RenderWindow &janela)
        : m_janela(janela),
          m_viewJogo(janela.getView()),
          m_escala(static_cast<float>(janela.getSize().x) / m_viewJogo.getSize().x)
    {
        m_janela.setView(m_janela.getDefaultView());
    }

    ~ViewDeJanela() { m_janela.setView(m_viewJogo); }

    ViewDeJanela(const ViewDeJanela &) = delete;
    ViewDeJanela &operator=(const ViewDeJanela &) = delete;

    // Escala jogo 
    float escala() const { return m_escala; }

    // Retângulo em coordenadas do jogo -> pixels da janela
    sf::FloatRect paraJanela(sf::FloatRect jogo) const
    {
        return sf::FloatRect({jogo.position.x * m_escala, jogo.position.y * m_escala},
                             {jogo.size.x * m_escala, jogo.size.y * m_escala});
    }

private:
    sf::RenderWindow &m_janela;
    sf::View m_viewJogo;
    float m_escala;
};

#endif