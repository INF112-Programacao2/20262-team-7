#include "core/hud/HudStatus.h"
#include <algorithm>
#include <cmath>
#include <string>
#include "core/hud/ViewDeJanela.h"
#include "ControlarPartida/Partida.h"
#include "ControlarPartida/Economia.h"
#include "ControlarPartida/Nucleo.h"

namespace
{
    // Coordenadas do JOGO 
    const sf::FloatRect AREA_ONDA({8.f, 5.f}, {100.f, 37.f});
    const sf::FloatRect AREA_VIDA({8.f, 47.f}, {100.f, 25.f});
    const sf::Vector2f CENTRO_FICHA{150.f, 39.f};
    const float TAM_FICHA = 33.f;
    const float X_SALDO = 172.f;

    const std::string ICONE_VIDA = "nucleo.png"; 
    const std::string ICONE_FICHA = "ficha.ru.png";
}

void HudStatus::desenharOnda(sf::RenderWindow &janela, int ondaAtual, int totalOndas)
{
    ViewDeJanela view(janela);
    const float s = view.escala();
    const float borda = std::max(1.f, std::round(2.f * s));

    const sf::FloatRect onda = view.paraJanela(AREA_ONDA);
    m_estilo.desenharPainel(janela, onda, CoresHud::Painel, CoresHud::Borda, borda);

    m_estilo.escreverCentralizado(janela,
                                  "ONDA " + std::to_string(ondaAtual) + "/" + std::to_string(totalOndas),
                                  EstiloHud::fonteMultiploDe8(9.f * s),
                                  {onda.position.x + onda.size.x / 2.f, onda.position.y + 12.f * s},
                                  CoresHud::Texto, std::round(s), false);

    const int n = std::clamp(totalOndas, 1, 10);
    const float pad = 8.f * s;
    const float gap = 4.f * s;
    const float largSeg = (onda.size.x - 2.f * pad - (n - 1) * gap) / n;
    for (int i = 0; i < n; ++i)
    {
        const sf::FloatRect seg({onda.position.x + pad + i * (largSeg + gap), onda.position.y + 24.f * s},
                                {largSeg, 6.f * s});
        const bool cheio = i < ondaAtual;
        m_estilo.desenharPainel(janela, seg,
                                cheio ? CoresHud::Ouro : CoresHud::TextoApagado,
                                CoresHud::Borda, std::max(1.f, std::round(s)));
    }
}

void HudStatus::desenharNucleoESaldo(sf::RenderWindow &janela, Partida &partida)
{
    ViewDeJanela view(janela);
    const float s = view.escala();
    const float borda = std::max(1.f, std::round(2.f * s));

    // ---- Vida do núcleo ----
    const int vidaAtual = partida.getNucleo().getVidaAtual();
    const int vidaMax = partida.getNucleo().getVidaMaxima();

    const sf::FloatRect vida = view.paraJanela(AREA_VIDA);
    m_estilo.desenharPainel(janela, vida, CoresHud::Painel, CoresHud::Borda, borda);

    const float yVida = vida.position.y + vida.size.y / 2.f;
    m_estilo.desenharImagem(janela, ICONE_VIDA, vida.position.x + 14.f * s, yVida, 20.f * s);

    const bool perigo = vidaAtual <= vidaMax * 0.3f;
    m_estilo.escrever(janela, std::to_string(vidaAtual) + "/" + std::to_string(vidaMax),
                      EstiloHud::fonteMultiploDe8(10.f * s),
                      vida.position.x + 28.f * s, yVida,
                      perigo ? CoresHud::Alerta : CoresHud::Texto, std::round(s));

    // ---- Saldo ----
    m_estilo.desenharImagem(janela, ICONE_FICHA, CENTRO_FICHA.x * s, CENTRO_FICHA.y * s, TAM_FICHA * s);
    m_estilo.escrever(janela, std::to_string(partida.getEconomia().getSaldo()),
                      EstiloHud::fonteMultiploDe8(16.f * s),
                      X_SALDO * s, CENTRO_FICHA.y * s, CoresHud::Ficha, 2.f * s);
}