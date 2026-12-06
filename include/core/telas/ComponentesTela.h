#ifndef COMPONENTESTELA
#define COMPONENTESTELA
#include <SFML/Graphics.hpp>
#include <map>
#include <string>

// Peças visuais compartilhadas pelas telas (painel, botão com tecla, título, aviso, sprites...).
// O GerenciadorDeTelas é o dono; as telas usam por m_gerenciador.ui().
class ComponentesTela {
    public:
        ComponentesTela(); // carrega fontes e imagens; lança ImagemNaoEncontradaException se faltar

        void painel(sf::RenderWindow& janela, sf::FloatRect area);
        void botaoTecla(sf::RenderWindow& janela, sf::FloatRect area, const std::string& tecla,
                        const std::string& texto, bool destacado);
        void titulo(sf::RenderWindow& janela, const std::string& texto, unsigned tamanho,
                    sf::Vector2f centro, sf::Color cor = sf::Color(255, 220, 60));
        void iconeAviso(sf::RenderWindow& janela, sf::Vector2f centro);

        // Imagem de assets/imagens/ centralizada no ponto, ajustada a 'tamanho' pixels (com sombra no chão)
        void sprite(sf::RenderWindow& janela, const std::string& arquivo, sf::Vector2f centro,
                    float tamanho, bool sombra = true);

        // Confetes fixos (sempre nos mesmos pontos) espalhados numa região
        void confetes(sf::RenderWindow& janela, sf::FloatRect regiao, unsigned semente, bool alegre);

        // As 3 caixas do fim de jogo: Ondas, Núcleo e Tempo (núcleo em vermelho se zerou)
        void estatisticas(sf::RenderWindow& janela, int onda, int totalOndas,
                          int vida, int vidaMax, int segundos);

    private:
        const sf::Texture& imagem(const std::string& arquivo); // carrega na primeira vez
        void caixaEstatistica(sf::RenderWindow& janela, sf::FloatRect area, const std::string& rotulo,
                              const std::string& valor, sf::Color corValor);

        sf::Font m_fonte;      // PressStart2P (títulos, botões e valores)
        sf::Font m_fonteTexto; // PixelifySans (rótulos pequenos)
        sf::Texture m_aviso;   // assets/imagens/aviso.png
        std::map<std::string, sf::Texture> m_imagens; // sprites já carregados
};

#endif