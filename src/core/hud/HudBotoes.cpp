#include "core/hud/HudBotoes.h"
#include <array>
#include <string>
#include "core/hud/ViewDeJanela.h"

namespace
{
    struct InfoBotao
    {
        AcaoHud acao;
        sf::Keyboard::Key tecla;
        std::string imagem;
    };

    const std::array<InfoBotao, HudBotoes::TOTAL> BOTOES = {{
        {AcaoHud::Pausar, sf::Keyboard::Key::P, "hud_botao_pausa.png"},
        {AcaoHud::Ajuda, sf::Keyboard::Key::H,"hud_botao_ajuda.png"},
        {AcaoHud::Reiniciar, sf::Keyboard::Key::R, "hud_botao_reiniciar.png"},
        {AcaoHud::Sair, sf::Keyboard::Key::S,"hud_botao_sair.png"},
    }};

    const float INICIO_X = 617.f;
    const float TOPO_Y = 5.f;
    const float TAMANHO = 26.f;
    const float ESPACO = 6.f;
}

sf::FloatRect HudBotoes::area(int i)
{
    const int coluna = i % 2, linha = i / 2;
    return sf::FloatRect({INICIO_X + coluna * (TAMANHO + ESPACO), TOPO_Y + linha * (TAMANHO + ESPACO)},
                         {TAMANHO, TAMANHO});
}

void HudBotoes::desenhar(sf::RenderWindow &janela, bool /*destacado*/)
{
    ViewDeJanela view(janela);

    for (int i = 0; i < TOTAL; ++i)
    {
        const InfoBotao &b = BOTOES[i];
        const sf::FloatRect a = view.paraJanela(area(i));

        const std::string &arquivo = b.imagem;

        m_estilo.desenharImagem(janela, arquivo,
                                a.position.x + a.size.x / 2.f, a.position.y + a.size.y / 2.f,
                                a.size.x);
    }
}

AcaoHud HudBotoes::clique(sf::Vector2f pos) const
{
    for (int i = 0; i < TOTAL; ++i)
        if (area(i).contains(pos))
            return BOTOES[i].acao;
    return AcaoHud::Nenhuma;
}

AcaoHud HudBotoes::tecla(sf::Keyboard::Key tecla) const
{
    for (const InfoBotao &b : BOTOES)
        if (b.tecla == tecla)
            return b.acao;
    return AcaoHud::Nenhuma;
}