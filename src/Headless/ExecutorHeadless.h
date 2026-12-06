#ifndef EXECUTORHEADLESS
#define EXECUTORHEADLESS

#include <iosfwd>
#include <string>

// Resultado de uma execução em lote (sem interface)
struct ResultadoHeadless {
    bool ok = false;          // false = o arquivo não pôde ser lido ou a execução falhou
    std::string resultado;    // "VITORIA", "DERROTA", "TEMPO_ESGOTADO" ou "ERRO"
    std::string mensagem;     // explicação do erro, quando ok == false
};

// Modo headless: lê de um arquivo a configuração da fase e os comandos do jogador,
// executa a partida sem janela e grava um arquivo de saída com o log e o resultado.
//
// Formato do arquivo de entrada (uma instrução por linha; '#' começa um comentário):
//
//   FASE <nome> [dificuldade]           (padrão: Headless media)
//   TABULEIRO <linhas> <colunas>        (padrão: o tamanho do tabuleiro do jogo)
//   SALDO <fichas>                      (padrão: 100)
//   NUCLEO <vida>                       (padrão: 10)
//   DEFENSORES <id> <id> ...            (padrão: estudante professor monitor cozinheiro)
//   ONDA [atraso_em_passos]             abre uma onda; as linhas INIMIGO abaixo pertencem a ela
//   INIMIGO <tipo> <quantidade> <intervalo_em_passos>
//
//   POSICIONAR <defensor> <linha> <coluna>   (linha e coluna do tabuleiro, começando em 0)
//   AVANCAR <passos>                         (1 passo = 0,1 s)
//
// Depois do último comando, se a partida ainda não acabou, ela continua sozinha
// (sem novas jogadas) até a vitória ou a derrota.
class ExecutorHeadless {
public:
    // Segurança contra partidas que nunca terminam: 100000 passos = 10000 s de jogo
    static constexpr int LIMITE_DE_PASSOS = 100000;

    // Lê 'caminhoEntrada' e grava o log e o resultado em 'caminhoSaida'
    // (as pastas do arquivo de saída são criadas se não existirem)
    static ResultadoHeadless executar(const std::string& caminhoEntrada,
                                      const std::string& caminhoSaida);

    // Mesma coisa, mas com fluxos (útil para testar sem arquivos)
    static ResultadoHeadless executar(std::istream& entrada, std::ostream& saida);

    static const std::string& getCaminhoSaida(); // Exibe o caminho do último arquivo de saída gravado (ou vazio se não houve saída)

private:
    static std::string s_caminhoSaida;
};

#endif