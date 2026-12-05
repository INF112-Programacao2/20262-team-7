# 20262-team-7 — Tower Defense UFV

Jogo no estilo *tower defense*, semelhante a *Plants vs. Zombies*, com temática da Universidade Federal de Viçosa (UFV). O jogador posiciona defensores em um tabuleiro para proteger o núcleo da base contra ondas de inimigos que ficam gradualmente mais fortes.

---

## 👥 Integrantes

| Nome | Matrícula |
|------|-----------|
| Denyse Freitas Santos | 124693 |
| Gustavo Lopes Pimenta | 124684 |
| Luisa Sousa Sarti | 124666 |
| Pedro Henrique Marques Lucas | 124682 |

---

## 📌 Sumário

- [Integrantes](#-integrantes)
- [Sobre o jogo](#-sobre-o-jogo)
  - [Ambientação](#️-ambientação)
  - [Modos de operação](#️-modos-de-operação)
- [Estrutura do repositório](#-estrutura-do-repositório)
- [Tecnologias](#️-tecnologias)
- [Status do projeto](#-status-do-projeto)
- [Como compilar e executar](#-como-compilar-e-executar)
  - [Requisitos](#requisitos)
  - [Executar o jogo](#executar-o-jogo)
  - [Controles](#controles)
  - [Testes](#testes)

---

## 🎮 Sobre o jogo

### 🗺️ Ambientação

Os defensores representam figuras da vida universitária e os inimigos representam as "ameaças" do semestre. O recurso do jogo são as **fichas do RU**, usadas para comprar e posicionar defensores.

**🛡️ Defensores (as "torres")**

| Defensor | Função | Comportamento |
|----------|--------|---------------|
| Estudante de Informática | Ataque | Dispara projéteis na própria linha |
| Professor de Cálculo | Dano forte | Dano elevado, com recarga longa |
| Monitor da Turma | Suporte | Fortalece ou cura defensores vizinhos |
| Cozinheiro do RU | Geração de recursos | Gera fichas periodicamente |

**👾 Inimigos (as "ameaças" do semestre)**

| Inimigo | Característica | Papel |
|---------|----------------|-------|
| Prova Surpresa | Rápida e frágil | Comum |
| Prazo de Entrega | Equilíbrio entre velocidade e resistência | Comum |
| Reprovação | Lenta e muito resistente | Chefe |

---

### 🕹️ Modos de operação

| Modo | Descrição |
|------|-----------|
| **Interativo (GUI)** | Partida em tempo real, com defensores escolhidos e posicionados com o mouse. Interface em **SFML**. |
| **Headless (lote)** | Lê de um arquivo a configuração da fase e os comandos (posicionamentos e avanço de tempo), executa a partida sem interface e grava um arquivo de saída com log e estatísticas finais. |

---

## 📂 Estrutura do repositório

```text
20262-team-7/
├── assets/                  # imagens e fontes do jogo
├── docs/                    # User Stories e Cartões CRC
├── include/core/            # cabeçalhos da interface (Aplicacao, mapa, HUD, telas)
├── src/
│   ├── main.cpp             # ponto de entrada do jogo (make IniciarPartida)
│   ├── ControlarPartida/    # Partida, Fase, GerenciadorDeOndas, Economia, Nucleo e estados
│   ├── core/                # interface gráfica em SFML: janela, mapa, HUD e telas
│   └── *.cpp / *.h          # defensores, inimigos, projéteis, Tabuleiro e FabricaDeEntidades
├── testes/
│   ├── backend/             # testes das regras do jogo, sem interface (veja o readme da pasta)
│   ├── interface/           # testes da interface, executados com make TESTE=n
│   └── testes_desatualizados/   # testes antigos, mantidos só como histórico
├── Makefile
└── README.md
```

**Como as partes se conectam:** a `main` cria uma `Fase` (tabuleiro, saldo, núcleo e ondas) e uma
`Partida`, que controla o estado do jogo (não iniciada, em andamento, pausada, vitória ou derrota)
e a cada passo de 0,1 s avança os inimigos, defensores e projéteis. A `Aplicacao` (SFML) desenha
a partida e repassa o mouse e o teclado para ela.

---

## 🛠️ Tecnologias

| Categoria | Ferramenta |
|-----------|------------|
| Linguagem | C++17 |
| Interface gráfica | SFML |
| Build | Make + g++ |
| Controle de versão | Git / GitHub |

---

## Status das Entidades (valores provisórios)
| Entidade | Vida | Dano | Suporte | Farm | Custo(🛡️) | Velocidade(👾) |
|----------|------|------|------|------|-----------|-----------------|
|🛡️ Estudante de Informática| 50 | 5 | - | - | 10 | - |
|👾 Prova Surpresa | 25 | 5 | - | - | - | 20 |
|🛡️ Professor de Cálculo | 75 | 25 | - | - | 50 | - |
|👾 Prazo de Entrega | 50 | 10 | - | - | - | 10 |
|🛡️ Monitor da Turma | 50 | - | 20 | - | 35 | - |
|👾 Reprovação | 150 | 25 | - | - | - | 5 |
|🛡️ Cozinheiro do RU | 30 | - | - | 25 | 25 | - |

> Dentro do código, para fins de testes, foram usados medidas de passo para avaliar o andamento.
> Por exemplo, 10 passos das entidades equivaleria a 1 segundo.

---

## 📊 Status do projeto

| Parte | Situação |
|-------|----------|
| Entidades (defensores, inimigos, projéteis), Tabuleiro e fábrica | Implementado |
| Controle da partida (Partida, Fase, ondas, economia, núcleo, estados) | Implementado |
| Interface gráfica (menu, jogo, pausa, vitória, derrota e HUD) | Implementado |
| Modo headless (leitura de arquivo, execução em lote e relatório) | Em andamento |
| Catálogo com várias fases | Em andamento (hoje há uma fase, definida em `src/main.cpp`) |

---

## 🚀 Como compilar e executar

### Requisitos

- `g++` com suporte a C++17 e `make`
- **SFML 3** (o código usa a API da SFML 3; a versão 2.x não compila)
  - Windows (MSYS2): instale o pacote `sfml` do ambiente que você usa, por exemplo
    `pacman -S mingw-w64-ucrt-x86_64-sfml`
  - Linux: o pacote da sua distribuição precisa ser da versão 3; se for a 2.x, compile a SFML 3 pelo código-fonte

### Executar o jogo

Na **raiz do projeto** (onde ficam o `Makefile` e a pasta `assets/`):

```bash
make IniciarPartida
```

Isso compila tudo na pasta `build/` e abre o jogo. Para apagar os arquivos compilados: `make clean`.

> Se aparecer `No targets specified and no makefile found`, o terminal não está na raiz do projeto.
> Se as imagens não forem encontradas, também é sinal de que o programa não foi executado a partir da raiz.

### Controles

- **Menu:** `Enter` inicia a partida.
- **Durante o jogo:** o mouse escolhe e posiciona os defensores (cartas no topo da tela);
  `Esc` ou `Espaço` pausam, e os botões do HUD pausam, reiniciam ou saem.
- **Pausa:** `Esc`, `P` ou `Espaço` retomam.

### Testes

- **Interface** (abre uma janela): `make TESTE=6` roda o teste 6, com 3 ondas. O número vai de 1 a 6.
- **Regras do jogo (backend)**, sem janela: os comandos de compilação ficam em
  [`testes/backend/readme.md`](testes/backend/readme.md) e são executados a partir da pasta `testes/backend`.

---

*Projeto final de Programação II (INF 112) — Universidade Federal de Viçosa (UFV)*