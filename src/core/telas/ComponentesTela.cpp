#include "core/telas/ComponentesTela.h"
#include "core/interface.h"   // DIR_FONTES e ImagemNaoEncontradaException
#include "core/mapa.h"        // Mapa::DIR_IMAGENS
#include <algorithm>
#include <cmath>
#include <utility>

namespace {
    const sf::Color AMARELO(255, 220, 60);
    const sf::Color VERMELHO(255, 90, 90);
    const sf::Color AZUL_PAINEL(36, 36, 94);
    const sf::Color AZUL_DESTAQUE(58, 58, 138);
    const sf::Color AZUL_CAIXA(26, 26, 70);
    const sf::Color ROXO(88, 88, 176);
    const sf::Color AZUL_ESCURO(20, 20, 50); // contorno dos títulos

    constexpr unsigned TAMANHO_TEXTO_BOTAO = 12; // ajustar aqui se o texto ficar grande/pequeno
    constexpr float TAMANHO_AVISO = 60.f;  // tamanho do ícone na tela (60x60)
    constexpr float ALTURA_CABECALHO_CARTAO = 46.f; // faixa colorida no topo dos cartões

    // Centraliza o texto no ponto (arredondado, para a fonte pixelada não borrar)
    // Na vertical, mede um "H": assim acentos (Ú, Ã, Ó) não empurram o texto para baixo.
    void centralizar(sf::Text& t, sf::Vector2f centro) {
        const sf::FloatRect b = t.getLocalBounds();

        sf::Text referencia(t.getFont(), "H", t.getCharacterSize());
        referencia.setOutlineThickness(t.getOutlineThickness());
        const sf::FloatRect r = referencia.getLocalBounds();

        t.setOrigin({b.position.x + b.size.x / 2.f, r.position.y + r.size.y / 2.f});
        t.setPosition({std::round(centro.x), std::round(centro.y)});
    }
}

ComponentesTela::ComponentesTela() {
    const std::string fonte = Interface::DIR_FONTES + "PressStart2P-Regular.ttf";
    if (!m_fonte.openFromFile(fonte)) {
        throw ImagemNaoEncontradaException(fonte);
    }
    m_fonte.setSmooth(false);

    const std::string fonteTexto = Interface::DIR_FONTES + "PixelifySans-Bold.ttf";
    if (!m_fonteTexto.openFromFile(fonteTexto)) {
        throw ImagemNaoEncontradaException(fonteTexto);
    }
    m_fonteTexto.setSmooth(false);

    const std::string fonteLeve = Interface::DIR_FONTES + "PixelifySans-Regular.ttf";
    if (!m_fonteLeve.openFromFile(fonteLeve)) {
        throw ImagemNaoEncontradaException(fonteLeve);
    }
    m_fonteLeve.setSmooth(false);

    const std::string aviso = Mapa::DIR_IMAGENS + "aviso.png";
    if (!m_aviso.loadFromFile(aviso)) {
        throw ImagemNaoEncontradaException(aviso);
    }

    // Carrega os sprites das telas de fim de jogo agora, para falhar cedo se algum faltar
    for (const char* arquivo : {"aluno.png", "Professor.png", "Monitor.png", "cozinheiro.png",
                                "prova_surpresa.png", "reprovacao.png", "prazo_de_entrega.png"}) {
        imagem(arquivo);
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

    // Etiqueta da tecla (à esquerda): quadrada para uma letra (R, S); para nomes como ESC
    // a letra fica menor e a etiqueta mais larga
    float larguraEtiqueta = lado;
    unsigned tamanhoTecla = TAMANHO_TEXTO_BOTAO;
    if (tecla.size() > 1) {
        tamanhoTecla = 8;
        const sf::Text medida(m_fonte, sf::String::fromUtf8(tecla.begin(), tecla.end()), tamanhoTecla);
        larguraEtiqueta = std::max(lado, medida.getLocalBounds().size.x + 12.f);
    }

    if (!tecla.empty()) {
        sf::RectangleShape etiqueta({larguraEtiqueta, lado});
        etiqueta.setPosition({area.position.x + 7.f, area.position.y + 7.f});
        etiqueta.setFillColor(AZUL_PAINEL);
        etiqueta.setOutlineColor(ROXO);
        etiqueta.setOutlineThickness(-2.f);
        janela.draw(etiqueta);

        sf::Text t(m_fonte, sf::String::fromUtf8(tecla.begin(), tecla.end()), tamanhoTecla);
        t.setFillColor(corTexto);
        centralizar(t, {area.position.x + 7.f + larguraEtiqueta / 2.f, area.position.y + area.size.y / 2.f});
        janela.draw(t);
    }

    // Texto no centro do botão; se encostaria na etiqueta, é empurrado para a direita
    sf::Text t(m_fonte, sf::String::fromUtf8(texto.begin(), texto.end()), TAMANHO_TEXTO_BOTAO);
    t.setFillColor(corTexto);
    float cx = area.position.x + area.size.x / 2.f;
    if (!tecla.empty()) {
        cx = std::max(cx, area.position.x + 7.f + larguraEtiqueta + 8.f + t.getLocalBounds().size.x / 2.f);
    }
    centralizar(t, {cx, area.position.y + area.size.y / 2.f});
    janela.draw(t);
}

void ComponentesTela::titulo(sf::RenderWindow& janela, const std::string& texto, unsigned tamanho,
                             sf::Vector2f centro, sf::Color cor) {
    sf::Text t(m_fonte, sf::String::fromUtf8(texto.begin(), texto.end()), tamanho);
    t.setFillColor(cor);
    t.setOutlineColor(AZUL_ESCURO);
    t.setOutlineThickness(2.5);
    centralizar(t, centro);
    janela.draw(t);
}

// overload -> específico para TelaInicial que não tem contorno
void ComponentesTela::titulo(sf::RenderWindow& janela, const std::string& texto, unsigned tamanho,
                             sf::Vector2f centro, sf::Color cor, float contorno) {
    sf::Text t(m_fonte, sf::String::fromUtf8(texto.begin(), texto.end()), tamanho);
    t.setFillColor(cor);
    t.setOutlineColor(AZUL_ESCURO);
    t.setOutlineThickness(contorno);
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

void ComponentesTela::cartao(sf::RenderWindow& janela, sf::FloatRect area, const std::string& titulo,
                             bool selecionado) {
    // Sombra
    sf::RectangleShape sombra(area.size);
    sombra.setPosition({area.position.x + 2.f, area.position.y + 3.f});
    sombra.setFillColor(sf::Color(0, 0, 0, 110));
    janela.draw(sombra);

    // Corpo
    sf::RectangleShape corpo(area.size);
    corpo.setPosition(area.position);
    corpo.setFillColor(selecionado ? AZUL_DESTAQUE : AZUL_PAINEL);
    janela.draw(corpo);

    // Cabeçalho: faixa colorida no topo, dentro da borda
    sf::RectangleShape cabecalho({area.size.x - 4.f, ALTURA_CABECALHO_CARTAO - 2.f});
    cabecalho.setPosition({area.position.x + 2.f, area.position.y + 2.f});
    cabecalho.setFillColor(selecionado ? AMARELO : ROXO);
    janela.draw(cabecalho);

    // Borda por cima de tudo (espessura negativa = para dentro)
    sf::RectangleShape borda(area.size);
    borda.setPosition(area.position);
    borda.setFillColor(sf::Color::Transparent);
    borda.setOutlineColor(selecionado ? AMARELO : sf::Color(235, 235, 255));
    borda.setOutlineThickness(-2.f);
    janela.draw(borda);

    // Título no meio do cabeçalho
    sf::Text t(m_fonte, sf::String::fromUtf8(titulo.begin(), titulo.end()), 16);
    t.setFillColor(selecionado ? AZUL_PAINEL : sf::Color::White);
    centralizar(t, {area.position.x + area.size.x / 2.f, area.position.y + ALTURA_CABECALHO_CARTAO / 2.f});
    janela.draw(t);
}

void ComponentesTela::caixaIcone(sf::RenderWindow& janela, sf::FloatRect area) {
    sf::RectangleShape caixa(area.size);
    caixa.setPosition(area.position);
    caixa.setFillColor(AZUL_CAIXA);
    caixa.setOutlineColor(ROXO);
    caixa.setOutlineThickness(-2.f);
    janela.draw(caixa);
}

void ComponentesTela::etiquetaTecla(sf::RenderWindow& janela, sf::FloatRect area, const std::string& texto,
                                    bool selecionada) {
    sf::RectangleShape caixa(area.size);
    caixa.setPosition(area.position);
    caixa.setFillColor(selecionada ? AMARELO : AZUL_PAINEL);
    caixa.setOutlineColor(selecionada ? AMARELO : sf::Color(235, 235, 255));
    caixa.setOutlineThickness(-2.f);
    janela.draw(caixa);

    sf::Text t(m_fonte, sf::String::fromUtf8(texto.begin(), texto.end()), 8);
    t.setFillColor(selecionada ? AZUL_PAINEL : sf::Color::White);
    centralizar(t, {area.position.x + area.size.x / 2.f, area.position.y + area.size.y / 2.f});
    janela.draw(t);
}

void ComponentesTela::textoCorpo(sf::RenderWindow& janela, const std::string& texto, unsigned tamanho,
                                 sf::Vector2f centro, sf::Color cor, float larguraMax) {
    sf::Text t(m_fonteTexto, sf::String::fromUtf8(texto.begin(), texto.end()), tamanho);

    // Texto comprido: diminui o tamanho até caber
    if (larguraMax > 0.f) {
        while (t.getCharacterSize() > 8 && t.getLocalBounds().size.x > larguraMax) {
            t.setCharacterSize(t.getCharacterSize() - 1);
        }
    }

    t.setFillColor(cor);
    t.setOutlineColor(AZUL_ESCURO);
    t.setOutlineThickness(1.25);
    centralizar(t, centro);
    janela.draw(t);
}

const sf::Texture& ComponentesTela::imagem(const std::string& arquivo) {
    auto it = m_imagens.find(arquivo);
    if (it != m_imagens.end()) return it->second;

    sf::Texture textura;
    const std::string caminho = Mapa::DIR_IMAGENS + arquivo;
    if (!textura.loadFromFile(caminho)) {
        throw ImagemNaoEncontradaException(caminho);
    }
    return m_imagens.emplace(arquivo, std::move(textura)).first->second;
}

void ComponentesTela::sprite(sf::RenderWindow& janela, const std::string& arquivo, sf::Vector2f centro,
                             float tamanho, bool sombra) {
    const sf::Texture& tex = imagem(arquivo);
    const sf::Vector2u t = tex.getSize();

    // Elipse escura no chão, embaixo do personagem
    if (sombra) {
        const float raio = tamanho * 0.4f;
        sf::CircleShape elipse(raio);
        elipse.setOrigin({raio, raio});
        elipse.setScale({1.f, 0.25f});
        elipse.setPosition({centro.x, centro.y + tamanho * 0.5f});
        elipse.setFillColor(sf::Color(0, 0, 0, 90));
        janela.draw(elipse);
    }

    sf::Sprite s(tex);
    const float escala = tamanho / static_cast<float>(std::max(t.x, t.y));
    s.setScale({escala, escala});
    s.setOrigin({t.x / 2.f, t.y / 2.f});
    s.setPosition({std::round(centro.x), std::round(centro.y)});
    janela.draw(s);
}

void ComponentesTela::confetes(sf::RenderWindow& janela, sf::FloatRect regiao, unsigned semente, bool alegre) {
    static const sf::Color FESTA[] = {AMARELO, sf::Color(255, 110, 150), sf::Color(90, 200, 255),
                                      sf::Color::White, sf::Color(120, 255, 120)};
    static const sf::Color FOGO[] = {VERMELHO, sf::Color(255, 150, 60), sf::Color(255, 200, 120)};

    // Gerador simples: a mesma semente dá sempre os mesmos pontos
    unsigned estado = semente;
    auto proximo = [&estado]() {
        estado = estado * 1664525u + 1013904223u;
        return (estado >> 8) & 0xFFFFu;
    };

    sf::RectangleShape quadrado({3.f, 3.f});
    for (int i = 0; i < 22; i++) {
        const float x = regiao.position.x + regiao.size.x * (proximo() / 65535.f);
        const float y = regiao.position.y + regiao.size.y * (proximo() / 65535.f);
        quadrado.setPosition({std::round(x), std::round(y)});
        quadrado.setFillColor(alegre ? FESTA[proximo() % 5] : FOGO[proximo() % 3]);
        janela.draw(quadrado);
    }
}

void ComponentesTela::caixaEstatistica(sf::RenderWindow& janela, sf::FloatRect area, const std::string& rotulo,
                                       const std::string& valor, sf::Color corValor) {
    sf::RectangleShape caixa(area.size);
    caixa.setPosition(area.position);
    caixa.setFillColor(AZUL_CAIXA);
    caixa.setOutlineColor(ROXO);
    caixa.setOutlineThickness(-2.f);
    janela.draw(caixa);

    const float cx = area.position.x + area.size.x / 2.f;

    sf::Text r(m_fonteTexto, sf::String::fromUtf8(rotulo.begin(), rotulo.end()), 11);
    r.setFillColor(sf::Color(225, 225, 255));
    centralizar(r, {cx, area.position.y + 13.f});
    janela.draw(r);

    sf::Text v(m_fonte, sf::String::fromUtf8(valor.begin(), valor.end()), 16);
    v.setFillColor(corValor);
    v.setOutlineColor(AZUL_ESCURO);
    v.setOutlineThickness(1.5f);
    centralizar(v, {cx, area.position.y + 31.f});
    janela.draw(v);
}

void ComponentesTela::estatisticas(sf::RenderWindow& janela, int onda, int totalOndas,
                                   int vida, int vidaMax, int segundos) {
    const int seg = segundos % 60;
    const std::string tempo = std::to_string(segundos / 60) + ":" + (seg < 10 ? "0" : "") + std::to_string(seg);

    caixaEstatistica(janela, sf::FloatRect({239.f, 318.f}, {98.f, 47.f}), "ONDAS",
                     std::to_string(onda) + "/" + std::to_string(totalOndas), AMARELO);
    caixaEstatistica(janela, sf::FloatRect({351.f, 318.f}, {98.f, 47.f}), "NÚCLEO",
                     std::to_string(vida) + "/" + std::to_string(vidaMax), vida <= 0 ? VERMELHO : AMARELO);
    caixaEstatistica(janela, sf::FloatRect({463.f, 318.f}, {98.f, 47.f}), "TEMPO", tempo, AMARELO);
}

// Texto alinhado à esquerda (tela como jogar)
void ComponentesTela::textoEsquerda(sf::RenderWindow& janela, const std::string& texto, unsigned tamanho,
                                    sf::Vector2f pos, sf::Color cor, bool negrito) {
    const sf::Font& fonte = negrito ? m_fonteTexto : m_fonteLeve;

    sf::Text t(fonte, sf::String::fromUtf8(texto.begin(), texto.end()), tamanho);
    t.setFillColor(cor);

    sf::Text referencia(fonte, "H", tamanho);

    const sf::FloatRect b = t.getLocalBounds();
    const sf::FloatRect r = referencia.getLocalBounds();

    t.setOrigin({b.position.x, r.position.y + r.size.y / 2.f});
    t.setPosition({std::round(pos.x), std::round(pos.y)});
    janela.draw(t);
}