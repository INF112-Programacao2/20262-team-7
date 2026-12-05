#include "core/hud/HudCards.h"
#include <algorithm>
#include <cmath>
#include <exception>
#include <iostream>
#include "core/hud/ViewDeJanela.h"
#include "FabricaDeEntidades.h"
#include "Defensor.h"

namespace
{
    const float INICIO_X = 267.f;
    const float TOPO_Y = 5.f;
    const float LARGURA = 71.f;
    const float ALTURA = 58.f;
    const float ESPACO = 10.f;
    const float LARG_TECLA = 32.f;
    const float ALT_TECLA = 16.f;
}

sf::FloatRect HudCards::areaCard(int i)
{
    return sf::FloatRect({INICIO_X + i * (LARGURA + ESPACO), TOPO_Y}, {LARGURA, ALTURA});
}

sf::FloatRect HudCards::areaClique(int i)
{
    sf::FloatRect a = areaCard(i);
    a.size.y += ALT_TECLA;
    return a;
}

std::string HudCards::imagemDoDefensor(const std::string &id)
{
    if (id == "estudante")
        return "aluno.png";
    if (id == "professor")
        return "Professor.png";
    if (id == "monitor")
        return "Monitor.png";
    if (id == "cozinheiro")
        return "cozinheiro.png";
    return "";
}

int HudCards::custoDoDefensor(const std::string &id)
{
    auto it = m_custos.find(id);
    if (it != m_custos.end())
        return it->second;

    int custo = -1;
    try
    {
        Defensor *d = FabricaDeEntidades::criar_defensor(id); // só para ler o custo
        custo = d->get_custo();
        delete d;
    }
    catch (const std::exception &)
    {
        // id desconhecido: o card fica sem custo
    }
    m_custos[id] = custo;
    return custo;
}

void HudCards::desenhar(sf::RenderWindow &janela, const std::vector<std::string> &disponiveis,
                        const std::string &selecionado, int saldo)
{
    ViewDeJanela view(janela);
    const float s = view.escala();
    const float borda = std::max(1.f, std::round(2.f * s));

    const unsigned tamTecla = EstiloHud::fonteMultiploDe8(10.f * s);
    const unsigned tamCusto = EstiloHud::fonteMultiploDe8(10.f * s);
    const float tamFicha = 14.f * s;
    const float espacoFicha = 4.f * s;

    const int total = std::min(MAX_CARDS, static_cast<int>(disponiveis.size()));
    for (int i = 0; i < total; ++i)
    {
        const std::string &id = disponiveis[i];
        const bool ativo = (id == selecionado);
        const sf::FloatRect a = view.paraJanela(areaCard(i));

        // Card
        m_estilo.desenharPainel(janela, a,
                                ativo ? CoresHud::PainelAtivo : CoresHud::Painel,
                                ativo ? CoresHud::Ouro : CoresHud::Borda,
                                ativo ? borda * 1.5f : borda);

        // Retrato do defensor
        const std::string arquivo = imagemDoDefensor(id);
        if (!arquivo.empty())
            m_estilo.desenharImagem(janela, arquivo, a.position.x + a.size.x / 2.f,
                                    a.position.y + 22.f * s, 36.f * s);

        // Custo: [ficha] número, centralizado no pé do card
        const int custo = custoDoDefensor(id);
        if (custo >= 0)
        {
            const bool semSaldo = custo > saldo;
            if (semSaldo) // escurece se não tem fichas suficientes
            {
                sf::RectangleShape escuro(a.size);
                escuro.setPosition(a.position);
                escuro.setFillColor(sf::Color(0, 0, 0, 140));
                janela.draw(escuro);
            }

            const std::string texto = std::to_string(custo);
            const float largTotal = tamFicha + espacoFicha + m_estilo.larguraTexto(texto, tamCusto);
            const float inicio = a.position.x + (a.size.x - largTotal) / 2.f;
            const float yLinha = a.position.y + a.size.y - 12.f * s;

            m_estilo.desenharImagem(janela, "ficha.ru.png", inicio + tamFicha / 2.f, yLinha, tamFicha);
            m_estilo.escrever(janela, texto, tamCusto, inicio + tamFicha + espacoFicha, yLinha,
                              semSaldo ? CoresHud::Alerta : CoresHud::Ficha, std::round(s));
        }

        // Etiqueta da tecla (dourada se selecionado)
        const sf::FloatRect tecla({a.position.x + (a.size.x - LARG_TECLA * s) / 2.f, a.position.y + a.size.y},
                                  {LARG_TECLA * s, ALT_TECLA * s});
        m_estilo.desenharPainel(janela, tecla, ativo ? CoresHud::Ouro : sf::Color::White,
                                CoresHud::Borda, borda);
        m_estilo.escreverCentralizado(janela, std::to_string(i + 1), tamTecla,
                                      {tecla.position.x + tecla.size.x / 2.f,
                                       tecla.position.y + tecla.size.y / 2.f},
                                      CoresHud::Borda, 0.f);
    }
}

bool HudCards::selecionarPorClique(sf::Vector2f pos, const std::vector<std::string> &disponiveis,
                                   std::string &selecionado) const
{
    const int total = std::min(MAX_CARDS, static_cast<int>(disponiveis.size()));
    for (int i = 0; i < total; ++i)
    {
        if (areaClique(i).contains(pos))
        {
            selecionado = disponiveis[i];
            std::cout << "[HUD] selecionado: " << selecionado << "\n";
            return true;
        }
    }
    return false;
}

bool HudCards::selecionarPorTecla(sf::Keyboard::Key tecla, const std::vector<std::string> &disponiveis,
                                  std::string &selecionado) const
{
    using K = sf::Keyboard::Key;
    int indice = -1;
    switch (tecla)
    {
    case K::Num1:
    case K::Numpad1:
        indice = 0;
        break;
    case K::Num2:
    case K::Numpad2:
        indice = 1;
        break;
    case K::Num3:
    case K::Numpad3:
        indice = 2;
        break;
    case K::Num4:
    case K::Numpad4:
        indice = 3;
        break;
    default:
        return false;
    }

    if (indice >= static_cast<int>(disponiveis.size()))
        return false;

    selecionado = disponiveis[indice];
    return true;
}