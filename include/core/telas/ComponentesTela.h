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
        void titulo(sf::RenderWindow& janela, const std::string& texto, unsigned tamanho,
                    sf::Vector2f centro, sf::Color cor, float contorno);
        void iconeAviso(sf::RenderWindow& janela, sf::Vector2f centro);

        // Cartão de escolha (ex.: modo de jogo): borda, cabeçalho com o título e corpo.
        // Selecionado = amarelo; senão, cabeçalho roxo com borda branca.
        void cartao(sf::RenderWindow& janela, sf::FloatRect area, const std::string& titulo, bool selecionado);

        // Caixa escura com borda roxa onde entram os ícones de um cartão
        void caixaIcone(sf::RenderWindow& janela, sf::FloatRect area);

        // Etiqueta de tecla pequena, ex.: "[1]" (preenchida de amarelo quando selecionada)
        void etiquetaTecla(sf::RenderWindow& janela, sf::FloatRect area, const std::string& texto, bool selecionada);

        // Texto de corpo (PixelifySans) centralizado, com contorno.
        // Se passar de larguraMax, o tamanho diminui sozinho até caber (0 = sem limite).
        void textoCorpo(sf::RenderWindow& janela, const std::string& texto, unsigned tamanho,
                        sf::Vector2f centro, sf::Color cor = sf::Color::White, float larguraMax = 0.f);

        // Imagem de assets/imagens/ centralizada no ponto, ajustada a 'tamanho' pixels (com sombra no chão)
        void sprite(sf::RenderWindow& janela, const std::string& arquivo, sf::Vector2f centro,
                    float tamanho, bool sombra = true);

        // Confetes fixos (sempre nos mesmos pontos) espalhados numa região
        void confetes(sf::RenderWindow& janela, sf::FloatRect regiao, unsigned semente, bool alegre);

        // As 3 caixas do fim de jogo: Ondas, Núcleo e Tempo (núcleo em vermelho se zerou)
        void estatisticas(sf::RenderWindow& janela, int onda, int totalOndas,
                          int vida, int vidaMax, int segundos);

        void textoEsquerda(sf::RenderWindow& janela, const std::string& texto, unsigned tamanho,
                   sf::Vector2f pos, sf::Color cor, bool negrito = false);

    private:
        const sf::Texture& imagem(const std::string& arquivo); // carrega na primeira vez
        void caixaEstatistica(sf::RenderWindow& janela, sf::FloatRect area, const std::string& rotulo,
                              const std::string& valor, sf::Color corValor);

        sf::Font m_fonte;      // PressStart2P (títulos, botões e valores)
        sf::Font m_fonteTexto; // PixelifySans (rótulos pequenos e textos de corpo)
        sf::Font m_fonteLeve;
        sf::Texture m_aviso;   // assets/imagens/aviso.png
        std::map<std::string, sf::Texture> m_imagens; // sprites já carregados
};

#endif