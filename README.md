# Tower Defense - Proteja a UFV!

Jogo no estilo *tower defense*, semelhante a *Plants vs. Zombies*, com temática da Universidade Federal de Viçosa (UFV). O jogador posiciona defensores em um tabuleiro para proteger o núcleo da base contra ondas de inimigos que ficam gradualmente mais fortes.

<p align="center">
  <img src="assets/capturas/jogo_andamento.png" alt="Partida em andamento" width="720">
</p>

---

## 👥 Integrantes

| Nome | Matrícula |
| :--- | :--- |
| Denyse Freitas Santos | 124693 |
| Gustavo Lopes Pimenta | 124684 |
| Luisa Sousa Sarti | 124666 |
| Pedro Henrique Marques Lucas | 124682 |

---

## 📌 Sumário

- [Integrantes](#-integrantes)
- [Sobre o jogo](#-sobre-o-jogo)
  - [Ambientação](#️-ambientação)
  - [Defensores](#️-defensores-as-torres)
  - [Inimigos](#-inimigos-as-ameaças-do-semestre)
  - [Ondas](#-ondas)
  - [Modos de operação](#️-modos-de-operação)
  - [Telas](#️-telas)
- [Controles e Atalhos](#️-controles-e-atalhos)
- [Estrutura do repositório](#-estrutura-do-repositório)
- [Tecnologias](#️-tecnologias)
- [Status das Entidades](#-status-das-entidades-valores-provisórios)
- [Status do projeto](#-status-do-projeto)
- [Como compilar e executar](#-como-compilar-e-executar)
  - [Requisitos](#requisitos)
  - [Modo headless](#modo-headless)
  - [Testes](#testes)

---

## 🎮 Sobre o jogo

### 🗺️ Ambientação

Os defensores representam figuras da vida universitária e os inimigos representam as "ameaças" do semestre. O recurso do jogo são as **fichas do RU**, usadas para comprar e posicionar defensores. Derrotar inimigos também rende fichas.

O tabuleiro tem **9 linhas × 14 colunas**. Os inimigos entram pela direita e andam em direção ao **núcleo**; cada inimigo que chega nele reduz a sua vida. Se a vida do núcleo chegar a zero, é **derrota**; se todas as ondas forem vencidas, é **vitória**.

### 🛡️ Defensores (as "torres")

| | Defensor | Função | Comportamento |
| :---: | :--- | :--- | :--- |
| <img src="assets/imagens/aluno.png" alt="Estudante de Informática" width="64"> | **Estudante de Informática** | Ataque | Dispara projéteis contra os inimigos da própria linha |
| <img src="assets/imagens/Professor.png" alt="Professor de Cálculo" width="64"> | **Professor de Cálculo** | Dano forte | Dano alto no inimigo mais próximo, com recarga longa |
| <img src="assets/imagens/Monitor.png" alt="Monitor da Turma" width="64"> | **Monitor da Turma** | Suporte | Cura os defensores vizinhos, inclusive nas diagonais |
| <img src="assets/imagens/cozinheiro.png" alt="Cozinheiro do RU" width="64"> | **Cozinheiro do RU** | Geração de recursos | Gera fichas periodicamente |

### 👾 Inimigos (as "ameaças" do semestre)

| | Inimigo | Característica | Papel |
| :---: | :--- | :--- | :--- |
| <img src="assets/imagens/prova_surpresa.png" alt="Prova Surpresa" width="64"> | **Prova Surpresa** | Rápida e frágil | Comum |
| <img src="assets/imagens/prazo_de_entrega.png" alt="Prazo de Entrega" width="64"> | **Prazo de Entrega** | Equilíbrio entre velocidade e resistência | Comum |
| <img src="assets/imagens/reprovacao.png" alt="Reprovação" width="64"> | **Reprovação** | Lenta e muito resistente | Chefe |

### 🌊 Ondas

A onda 1 começa **10 s** depois do início da partida, para dar tempo de posicionar os primeiros defensores. A fase começa com **200 fichas** e o núcleo com **20 de vida**.

| Onda | Inimigos |
| :---: | :--- |
| **1** | 4 Provas Surpresa |
| **2** | 3 Provas Surpresa + 3 Prazos de Entrega |
| **3** | 4 Prazos de Entrega + 2 Reprovações *(chefe)* |

---

### 🕹️ Modos de operação

| Modo | Descrição |
| :--- | :--- |
| **Interativo (GUI)** | Partida em tempo real, com defensores escolhidos e posicionados com o mouse (clicando ou arrastando) ou com o teclado. Interface em **SFML 3**. |
| **Headless (lote)** | Lê de um arquivo a configuração da fase e os comandos (posicionamentos e avanço de tempo), executa a partida sem janela de jogo e grava um arquivo de saída com o log e as estatísticas finais. Veja [Modo headless](#modo-headless). |

---

### 🖼️ Telas

| Tela inicial | Escolha do modo |
| :---: | :---: |
| ![Tela inicial](assets/capturas/tela_inicial.png) | ![Escolha do modo](assets/capturas/tela_menu.png) |

| Como jogar | Pause |
| :---: | :---: |
| ![Como jogar](assets/capturas/tela_como_jogar.png) | ![Pause](assets/capturas/tela_pause.png) |

| Confirmar saída | Confirmar reinício |
| :---: | :---: |
| ![Sair](assets/capturas/tela_sair.png) | ![Reiniciar](assets/capturas/tela_reiniciar.png) |

| Vitória | Derrota |
| :---: | :---: |
| ![Vitória](assets/capturas/tela_vitoria.png) | ![Derrota](assets/capturas/tela_derrota.png) |

| Relatório do headless |
| :---: |
| ![Relatório gerado](assets/capturas/tela_headless.png) |

---

## ⌨️ Controles e Atalhos

### Durante a Partida
| Comando | Ação |
| :--- | :--- |
| `1`–`4` ou **Clique na carta** | Selecionar defensor |
| **Clique** ou **Arrastar** no grid | Posicionar defensor em uma posição livre |
| **Clique direito** | Cancelar seleção |
| `P`, `Esc` ou `Espaço` | Pausar partida |
| `R` | Reiniciar partida *(ou botão no HUD)* |
| `H` | Abrir *Como jogar* *(ou botão no HUD)* |
| `S` | Sair *(ou botão no HUD)* |

### Menus e Telas
| Tela | Atalho | Ação |
| :--- | :--- | :--- |
| **Tela inicial** | `↑` `↓` + `Enter` | Navegar e selecionar opção |
| | `Espaço` / `H` / `S` | Jogar / Como jogar / Sair |
| **Escolha do modo** | `←` `→` + `Enter` | Alternar e confirmar modo |
| | `1` / `2` / `Esc` | Interativo / Headless / Voltar |
| **Como jogar** | `Enter` | Iniciar partida *(vindo do menu de modo)* |
| | `Esc`, `Backspace` ou `H` | Voltar |
| **Pausa** | `Esc`, `P` ou `Espaço` | Continuar |
| | `R` / `H` / `S` | Reiniciar / Como jogar / Sair |
| **Confirmação** | `S` / `N` ou `Esc` | Confirmar / Cancelar |
| **Fim de jogo** *(Vitória/Derrota)* | `R` / `S` | Reiniciar / Sair |
| **Relatório Headless** | `Esc` / `S` | Voltar ao início / Sair |

---

## 📂 Estrutura do repositório

```text
20262-team-7/
├── assets/                    # imagens, fontes e capturas de tela (capturas/)
├── docs/                      # Proposta do grupo, User Stories e Cartões CRC (PDF)
├── headless/                  # entrada.txt (exemplo de entrada) e saida.txt (relatório gerado)
├── include/core/              # cabeçalhos da interface (Aplicacao, mapa, HUD, telas)
├── src/
│   ├── main.cpp               # ponto de entrada do jogo (make IniciarPartida)
│   ├── ControlarPartida/      # Partida, Fase, GerenciadorDeOndas, Economia, Nucleo e estados
│   ├── Headless/              # ExecutorHeadless: leitura do arquivo, execução em lote e relatório
│   ├── core/                  # interface gráfica em SFML: janela, mapa, HUD e telas
│   └── *.cpp / *.h            # defensores, inimigos, projéteis, Tabuleiro e FabricaDeEntidades
├── testes/
│   ├── backend/               # testes das regras do jogo, sem interface (veja o readme da pasta)
│   ├── interface/             # testes da interface, executados com make TESTE=n
│   └── testes_desatualizados/ # testes antigos, mantidos só como histórico
├── Makefile
└── README.md
```

**Como as partes se conectam:** a `main` cria uma `Fase` (tabuleiro, saldo, núcleo e ondas) e uma `Partida`, que controla o estado do jogo (não iniciada, em andamento, pausada, vitória ou derrota) e a cada passo de `0,1 s` avança os inimigos, defensores e projéteis. A `Aplicacao` (SFML) desenha a partida, gerencia as telas e repassa o mouse e o teclado para ela. O modo headless usa as mesmas classes de regras (`Fase`, `Partida`), mas sem a interface.

---

## 🛠️ Tecnologias

| Categoria | Ferramenta |
| :--- | :--- |
| Linguagem | C++17 |
| Interface gráfica | SFML 3 |
| Build | Make + g++ |
| Controle de versão | Git / GitHub |

---

## 📊 Status das Entidades (valores provisórios)

| Entidade | Vida | Dano | Suporte | Farm | Custo (🛡️) | Velocidade (👾) |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| 🛡️ **Estudante de Informática** | 50 | 5 | - | - | 10 | - |
| 👾 **Prova Surpresa** | 25 | 5 | - | - | - | 20 |
| 🛡️ **Professor de Cálculo** | 75 | 25 | - | - | 50 | - |
| 👾 **Prazo de Entrega** | 50 | 10 | - | - | - | 10 |
| 🛡️ **Monitor da Turma** | 50 | - | 20 | - | 35 | - |
| 👾 **Reprovação** | 150 | 25 | - | - | - | 5 |
| 🛡️ **Cozinheiro do RU** | 30 | - | - | 25 | 25 | - |

> **Nota:** Dentro do código, para fins de testes, foram usadas medidas de passo para avaliar o andamento. Por exemplo, `10 passos` das entidades equivalem a `1 segundo`.

---

## 📈 Status do projeto

| Parte | Situação |
| :--- | :--- |
| Entidades (defensores, inimigos, projéteis), Tabuleiro e fábrica | ✅ Implementado |
| Controle da partida (Partida, Fase, ondas, economia, núcleo, estados) | ✅ Implementado |
| Interface gráfica (telas, mapa, cartas e HUD com saldo e vida do núcleo) | ✅ Implementado |
| Modo headless (leitura de arquivo, execução em lote e relatório) | ✅ Implementado |

---

## 🚀 Como compilar e executar

### Requisitos
 
| Ferramenta | Para que serve |
| :--- | :--- |
| **g++** *(C++17)* | Compilador do projeto |
| **make** | Lê o `Makefile` e automatiza a compilação |
| **Git** | Sistema de controle de versão, usado para clonar o repositório e mantê-lo atualizado com `git pull` |
| **SFML 3** | Biblioteca da interface gráfica *(o código usa a API da SFML 3; a versão 2.x não compila)* |
 
**Windows (MSYS2):**
 
1. Instale o [MSYS2](https://www.msys2.org/) e abra o terminal **MSYS2 UCRT64** pelo menu Iniciar.
   > Use sempre esse terminal para compilar. O CMD e o PowerShell não reconhecem os comandos usados pelo `Makefile` (`find`, `mkdir -p` e `rm -rf`).
2. Atualize o MSYS2 *(se a janela fechar sozinha, abra-a de novo e execute `pacman -Su`)*:
```bash
pacman -Syu
```
3. Instale o compilador, o `make`, o Git e a SFML 3:
```bash
pacman -S mingw-w64-ucrt-x86_64-gcc make git mingw-w64-ucrt-x86_64-sfml
```
 
**Linux:** instale o `g++`, o `make` e o Git pelo gerenciador de pacotes da distribuição. A SFML precisa ser da versão 3:
 
- **Arch / Manjaro:** `sudo pacman -S base-devel git sfml` já instala tudo, com a SFML 3.
- **Ubuntu 26.04 ou mais recente:** `sudo apt install build-essential git libsfml-dev` já instala a SFML 3.
- **Ubuntu 25.10 ou anterior** *(como o 24.04)*: o `apt` instala a SFML 2.6, que não é compatível. Compile a SFML 3 pelo código-fonte seguindo o [guia oficial da SFML](https://www.sfml-dev.org/tutorials/3.0/getting-started/build-from-source/).
 
**1. Baixe o projeto:**
 
```bash
git clone https://github.com/INF112-Programacao2/20262-team-7.git
cd 20262-team-7
```
 
**2. Compile e rode** *(sempre a partir da **raiz do projeto**, onde ficam o `Makefile` e a pasta `assets/`)*:
 
```bash
make IniciarPartida
```
 
Isso compila tudo na pasta `build/` e abre o jogo (a primeira compilação demora um pouco). Para apagar os arquivos compilados, execute `make clean`.
 
> ⚠️ Se aparecer `No targets specified and no makefile found`, o terminal não está na raiz do projeto. Se as imagens não forem encontradas, também é sinal de que o programa não foi executado a partir da raiz.
 
---

### Modo headless

No menu de escolha do modo, a opção **Headless** lê o arquivo [`headless/entrada.txt`](headless/entrada.txt), executa a partida sem janela de jogo e grava o relatório em `headless/saida.txt`. Se houver erro no arquivo de entrada, a mensagem aparece no próprio menu.

**Formato do arquivo de entrada** *(uma instrução por linha; `#` inicia um comentário)*:

| Instrução | Descrição |
| :--- | :--- |
| `FASE <nome> [dificuldade]` | Nome e dificuldade da fase |
| `TABULEIRO <linhas> <colunas>` | Tamanho do tabuleiro *(padrão: o do jogo)* |
| `SALDO <fichas>` | Saldo inicial *(padrão: 100)* |
| `NUCLEO <vida>` | Vida do núcleo *(padrão: 10)* |
| `DEFENSORES <id> ...` | Defensores liberados: `estudante`, `professor`, `monitor`, `cozinheiro` |
| `ONDA [atraso_em_passos]` | Abre uma onda; as linhas `INIMIGO` abaixo pertencem a ela |
| `INIMIGO <tipo> <quantidade> <intervalo_em_passos>` | Tipos: `prova_surpresa`, `prazo_de_entrega`, `reprovacao` |
| `POSICIONAR <defensor> <linha> <coluna>` | Posiciona um defensor *(linha e coluna começam em 0)* |
| `AVANCAR <passos>` | Avança o tempo da partida *(1 passo = 0,1 s)* |

Depois do último comando, se a partida ainda não acabou, ela continua sozinha (sem novas jogadas) até a vitória ou a derrota. O relatório traz o log de eventos e o resultado final: vitória, derrota ou tempo esgotado, tempo da partida, onda alcançada, vida do núcleo, saldo, fichas gastas, defensores posicionados, sobreviventes e inimigos restantes. Veja um exemplo em [`headless/saida.txt`](headless/saida.txt).

---

### Testes

- **Interface** *(abre uma janela)*: execute `make TESTE=6` para rodar o teste 6 (com 3 ondas). O número varia de `1` a `7`:
  - `1` e `2`: mostram apenas o mapa e os personagens parados;
  - `3`: exibe entidades e um projétil no tabuleiro;
  - `4` e `5`: rodam uma partida curta de uma onda;
  - `6`: roda a fase completa;
  - `7`: testa o sorteio das linhas dos inimigos.
- **Regras do jogo (backend)** *(sem janela)*: os comandos de compilação ficam em [`testes/backend/readme.md`](testes/backend/readme.md) e devem ser executados a partir da pasta `testes/backend`.

---

*Projeto final de Programação II (INF 112) — Universidade Federal de Viçosa (UFV)*