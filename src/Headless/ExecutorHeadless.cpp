#include "Headless/ExecutorHeadless.h"

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

#include "ControlarPartida/Partida.h"
#include "ControlarPartida/Fase.h"
#include "ControlarPartida/Economia.h"
#include "ControlarPartida/Nucleo.h"
#include "ControlarPartida/GerenciadorDeOndas.h"
#include "Tabuleiro.h"
#include "Defensor.h"
#include "Inimigo.h"
#include "FabricaDeEntidades.h"
#include "core/mapa.h"

namespace {

    // ---------------------------------------------------------------
    // Leitura do arquivo de entrada
    // ---------------------------------------------------------------

    struct Comando {
        enum class Tipo { Posicionar, Avancar };
        Tipo tipo = Tipo::Avancar;
        std::string defensor;
        int linha = 0;
        int coluna = 0;
        int passos = 0;
    };

    struct Configuracao {
        std::string nome = "Headless";
        std::string dificuldade = "media";
        int linhas = Mapa::LINHAS_JOGO;
        int colunas = Mapa::COLUNAS_JOGO;
        int saldo = 100;
        int vidaNucleo = 10;
        std::vector<std::string> defensores = {"estudante", "professor", "monitor", "cozinheiro"};
        std::vector<ConfigOnda> ondas;
        std::vector<Comando> comandos;
    };

    [[noreturn]] void erroNaLinha(int numero, const std::string& mensagem) {
        throw std::runtime_error("linha " + std::to_string(numero) + ": " + mensagem);
    }

    std::string maiusculas(std::string s) {
        for (char& c : s) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        return s;
    }

    std::vector<std::string> dividir(const std::string& texto) {
        std::istringstream fluxo(texto);
        std::vector<std::string> palavras;
        std::string palavra;
        while (fluxo >> palavra) palavras.push_back(palavra);
        return palavras;
    }

    int lerInteiro(const std::string& token, int numero, const std::string& nome, int minimo) {
        char* fim = nullptr;
        errno = 0;
        const long valor = std::strtol(token.c_str(), &fim, 10);
        if (token.empty() || *fim != '\0' || errno == ERANGE || valor > 1000000000L) {
            erroNaLinha(numero, nome + " precisa ser um número inteiro (recebi '" + token + "').");
        }
        if (valor < minimo) {
            erroNaLinha(numero, nome + " precisa ser pelo menos " + std::to_string(minimo) + ".");
        }
        return static_cast<int>(valor);
    }

    void exigirTokens(const std::vector<std::string>& t, std::size_t quantidade, int numero,
                      const std::string& uso) {
        if (t.size() != quantidade) erroNaLinha(numero, "uso: " + uso);
    }

    // A fábrica já sabe quais nomes existem: se o nome for inválido, ela lança a exceção
    void conferirDefensor(const std::string& id, int numero) {
        try {
            delete FabricaDeEntidades::criar_defensor(id);
        } catch (const std::invalid_argument& e) {
            erroNaLinha(numero, e.what());
        }
    }

    void conferirInimigo(const std::string& tipo, int numero) {
        try {
            delete FabricaDeEntidades::criar_inimigo(tipo, 0, 0.0);
        } catch (const std::invalid_argument& e) {
            erroNaLinha(numero, e.what());
        }
    }

    Configuracao ler(std::istream& entrada) {
        Configuracao cfg;
        std::string texto;
        int numero = 0;

        while (std::getline(entrada, texto)) {
            ++numero;

            const std::size_t comentario = texto.find('#');
            if (comentario != std::string::npos) texto.erase(comentario);

            const std::vector<std::string> t = dividir(texto);
            if (t.empty()) continue;

            const std::string chave = maiusculas(t[0]);

            if (chave == "FASE") {
                if (t.size() < 2 || t.size() > 3) erroNaLinha(numero, "uso: FASE <nome> [dificuldade]");
                cfg.nome = t[1];
                if (t.size() == 3) cfg.dificuldade = t[2];
            }
            else if (chave == "TABULEIRO") {
                exigirTokens(t, 3, numero, "TABULEIRO <linhas> <colunas>");
                cfg.linhas = lerInteiro(t[1], numero, "linhas", 1);
                cfg.colunas = lerInteiro(t[2], numero, "colunas", 1);
            }
            else if (chave == "SALDO") {
                exigirTokens(t, 2, numero, "SALDO <fichas>");
                cfg.saldo = lerInteiro(t[1], numero, "saldo", 0);
            }
            else if (chave == "NUCLEO") {
                exigirTokens(t, 2, numero, "NUCLEO <vida>");
                cfg.vidaNucleo = lerInteiro(t[1], numero, "vida do núcleo", 1);
            }
            else if (chave == "DEFENSORES") {
                if (t.size() < 2) erroNaLinha(numero, "uso: DEFENSORES <id> <id> ...");
                cfg.defensores.assign(t.begin() + 1, t.end());
                for (const std::string& id : cfg.defensores) conferirDefensor(id, numero);
            }
            else if (chave == "ONDA") {
                if (t.size() > 2) erroNaLinha(numero, "uso: ONDA [atraso_em_passos]");
                ConfigOnda onda;
                if (t.size() == 2) onda.atrasoPassos = lerInteiro(t[1], numero, "atraso da onda", 0);
                cfg.ondas.push_back(onda);
            }
            else if (chave == "INIMIGO") {
                exigirTokens(t, 4, numero, "INIMIGO <tipo> <quantidade> <intervalo_em_passos>");
                if (cfg.ondas.empty()) erroNaLinha(numero, "INIMIGO precisa vir depois de uma linha ONDA.");
                conferirInimigo(t[1], numero);
                GrupoDeInimigos grupo;
                grupo.tipo = t[1];
                grupo.quantidade = lerInteiro(t[2], numero, "quantidade", 1);
                grupo.intervaloPassos = lerInteiro(t[3], numero, "intervalo", 0);
                cfg.ondas.back().grupos.push_back(grupo);
            }
            else if (chave == "POSICIONAR") {
                exigirTokens(t, 4, numero, "POSICIONAR <defensor> <linha> <coluna>");
                conferirDefensor(t[1], numero);
                Comando c;
                c.tipo = Comando::Tipo::Posicionar;
                c.defensor = t[1];
                c.linha = lerInteiro(t[2], numero, "linha", 0);
                c.coluna = lerInteiro(t[3], numero, "coluna", 0);
                cfg.comandos.push_back(c);
            }
            else if (chave == "AVANCAR") {
                exigirTokens(t, 2, numero, "AVANCAR <passos>");
                Comando c;
                c.tipo = Comando::Tipo::Avancar;
                c.passos = lerInteiro(t[1], numero, "passos", 1);
                cfg.comandos.push_back(c);
            }
            else {
                erroNaLinha(numero, "instrução desconhecida '" + t[0] + "'.");
            }
        }

        if (cfg.ondas.empty()) {
            throw std::runtime_error("o arquivo precisa ter pelo menos uma ONDA.");
        }
        for (std::size_t i = 0; i < cfg.ondas.size(); ++i) {
            if (cfg.ondas[i].grupos.empty()) {
                throw std::runtime_error("a onda " + std::to_string(i + 1) + " não tem nenhuma linha INIMIGO.");
            }
        }
        return cfg;
    }

    // ---------------------------------------------------------------
    // Execução da partida
    // ---------------------------------------------------------------

    std::string tempoEmTexto(int passo) {
        return std::to_string(passo / 10) + "." + std::to_string(passo % 10) + " s";
    }

    class Execucao {
    public:
        Execucao(Partida& partida, std::ostream& saida)
            : m_partida(partida), m_saida(saida),
              m_ultimaOnda(partida.getGerenciadorDeOndas().getOndaAtual()),
              m_ultimaVida(partida.getNucleo().getVidaAtual()),
              m_ultimosDefensores(0) {}

        bool terminou() const { return m_partida.venceu() || m_partida.perdeu(); }
        int passo() const { return m_passo; }
        int posicionados() const { return m_posicionados; }
        int recusados() const { return m_recusados; }
        int fichasGastas() const { return m_fichasGastas; }

        void registrar(const std::string& mensagem) {
            m_saida << "[passo " << m_passo << " | " << tempoEmTexto(m_passo) << "] " << mensagem << "\n";
        }

        int contarDefensores() {
            Tabuleiro& tab = m_partida.getTabuleiro();
            int total = 0;
            for (int l = 0; l < tab.get_linhas(); ++l)
                for (int c = 0; c < tab.get_colunas(); ++c)
                    if (tab.get_defensor(l, c)) ++total;
            return total;
        }

        int contarInimigos() {
            Tabuleiro& tab = m_partida.getTabuleiro();
            int total = 0;
            for (int l = 0; l < tab.get_linhas(); ++l)
                total += static_cast<int>(tab.get_inimigos_na_linha(l).size());
            return total;
        }

        void posicionar(const Comando& cmd) {
            const std::string descricao = "POSICIONAR " + cmd.defensor + " (" +
                                          std::to_string(cmd.linha) + "," + std::to_string(cmd.coluna) + ")";

            const std::vector<std::string>& disponiveis = m_partida.getFase().getDefensoresDisponiveis();
            if (std::find(disponiveis.begin(), disponiveis.end(), cmd.defensor) == disponiveis.end()) {
                recusar(descricao, "defensor não disponível nesta fase");
                return;
            }

            Tabuleiro& tab = m_partida.getTabuleiro();
            if (!tab.posicao_valida(cmd.linha, cmd.coluna)) {
                recusar(descricao, "fora do tabuleiro");
                return;
            }
            if (Defensor* ocupante = tab.get_defensor(cmd.linha, cmd.coluna)) {
                recusar(descricao, "célula ocupada por " + ocupante->get_nome());
                return;
            }

            Defensor* novo = FabricaDeEntidades::criar_defensor(cmd.defensor);
            const int custo = novo->get_custo();
            Economia& economia = m_partida.getEconomia();

            if (economia.getSaldo() < custo) {
                const int saldo = economia.getSaldo();
                delete novo;
                recusar(descricao, "saldo insuficiente (saldo " + std::to_string(saldo) +
                                   ", custo " + std::to_string(custo) + ")");
                return;
            }

            try {
                tab.validar_e_posicionar(novo, cmd.linha, cmd.coluna);
            } catch (const std::exception& e) {
                delete novo; // se deu erro, o Tabuleiro não ficou com o defensor
                recusar(descricao, e.what());
                return;
            }

            economia.removerSaldo(custo);
            ++m_posicionados;
            m_fichasGastas += custo;
            ++m_ultimosDefensores;
            registrar(descricao + ": ok (custo " + std::to_string(custo) +
                      ", saldo " + std::to_string(economia.getSaldo()) + ")");
        }

        // Dá um passo (0,1 s). Devolve false se a partida acabou ou se o limite foi atingido
        bool darPasso() {
            if (terminou() || m_passo >= ExecutorHeadless::LIMITE_DE_PASSOS) return false;

            m_partida.executarCiclo();
            ++m_passo;
            registrarEventos();
            return true;
        }

        void avancar(int passos) {
            for (int i = 0; i < passos && darPasso(); ++i) {}
        }

        void avancarAteOFim() {
            while (darPasso()) {}
        }

        void iniciarRegistro() {
            m_ultimosDefensores = contarDefensores();
            registrar("partida iniciada (onda " + std::to_string(m_ultimaOnda) + " de " +
                      std::to_string(m_partida.getGerenciadorDeOndas().getTotalOndas()) + ")");
        }

    private:
        void recusar(const std::string& descricao, const std::string& motivo) {
            ++m_recusados;
            registrar(descricao + ": recusado, " + motivo);
        }

        // Escreve no log o que mudou durante o último passo
        void registrarEventos() {
            GerenciadorDeOndas& ondas = m_partida.getGerenciadorDeOndas();
            Nucleo& nucleo = m_partida.getNucleo();

            const int onda = ondas.getOndaAtual();
            if (onda != m_ultimaOnda) {
                m_ultimaOnda = onda;
                registrar("onda " + std::to_string(onda) + " de " + std::to_string(ondas.getTotalOndas()) + " em andamento");
            }

            const int vida = nucleo.getVidaAtual();
            if (vida < m_ultimaVida) {
                registrar("núcleo atingido: -" + std::to_string(m_ultimaVida - vida) +
                          " (vida " + std::to_string(vida) + "/" + std::to_string(nucleo.getVidaMaxima()) + ")");
                m_ultimaVida = vida;
            }

            const int defensores = contarDefensores();
            if (defensores < m_ultimosDefensores) {
                registrar("defensores destruídos: " + std::to_string(m_ultimosDefensores - defensores) +
                          " (restam " + std::to_string(defensores) + ")");
            }
            m_ultimosDefensores = defensores;

            if (m_partida.perdeu()) {
                registrar("o núcleo foi destruído: DERROTA");
            } else if (m_partida.venceu()) {
                registrar("todas as ondas foram vencidas: VITÓRIA");
            }
        }

        Partida& m_partida;
        std::ostream& m_saida;
        int m_passo = 0;
        int m_ultimaOnda;
        int m_ultimaVida;
        int m_ultimosDefensores;
        int m_posicionados = 0;
        int m_recusados = 0;
        int m_fichasGastas = 0;
    };

    void escreverCabecalho(std::ostream& s, const Configuracao& cfg) {
        s << "Fase: " << cfg.nome << " (" << cfg.dificuldade << ")\n"
          << "Tabuleiro: " << cfg.linhas << " linhas x " << cfg.colunas << " colunas\n"
          << "Saldo inicial: " << cfg.saldo << " fichas\n"
          << "Vida do núcleo: " << cfg.vidaNucleo << "\n"
          << "Ondas: " << cfg.ondas.size() << "\n"
          << "Defensores disponíveis:";
        for (const std::string& id : cfg.defensores) s << " " << id;
        s << "\nComandos: " << cfg.comandos.size() << "\n";
    }

    ResultadoHeadless simular(const Configuracao& cfg, std::ostream& saida) {
        Fase fase(cfg.nome, cfg.dificuldade, cfg.linhas, cfg.colunas, cfg.saldo, cfg.vidaNucleo,
                  cfg.defensores, cfg.ondas);
        Partida partida(fase);

        // Mesmos dois passos que o GerenciadorDeTelas usa para começar a jogar
        partida.iniciarPartida();
        if (!partida.estaEmAndamento()) partida.retomarPartida();

        escreverCabecalho(saida, cfg);
        saida << "\n=== LOG ===\n";

        Execucao exec(partida, saida);
        exec.iniciarRegistro();

        for (const Comando& cmd : cfg.comandos) {
            if (exec.terminou()) {
                exec.registrar("comando ignorado: a partida já terminou");
                continue;
            }
            if (cmd.tipo == Comando::Tipo::Posicionar) {
                exec.posicionar(cmd);
            } else {
                exec.registrar("AVANCAR " + std::to_string(cmd.passos));
                exec.avancar(cmd.passos);
            }
        }

        if (!exec.terminou()) {
            exec.registrar("fim dos comandos: a partida continua sem novas jogadas até terminar");
            exec.avancarAteOFim();
        }

        std::string resultado = "TEMPO_ESGOTADO";
        if (partida.venceu()) resultado = "VITORIA";
        else if (partida.perdeu()) resultado = "DERROTA";

        if (resultado == "TEMPO_ESGOTADO") {
            exec.registrar("limite de " + std::to_string(ExecutorHeadless::LIMITE_DE_PASSOS) +
                           " passos atingido sem vitória nem derrota");
        }

        GerenciadorDeOndas& ondas = partida.getGerenciadorDeOndas();
        Nucleo& nucleo = partida.getNucleo();
        const int sobreviventes = exec.contarDefensores();

        saida << "\n=== RESULTADO ===\n"
              << "RESULTADO: " << resultado << "\n"
              << "Tempo da partida: " << tempoEmTexto(exec.passo()) << " (" << exec.passo() << " passos)\n"
              << "Onda alcançada: " << ondas.getOndaAtual() << " de " << ondas.getTotalOndas() << "\n"
              << "Vida do núcleo: " << nucleo.getVidaAtual() << "/" << nucleo.getVidaMaxima() << "\n"
              << "Saldo final: " << partida.getEconomia().getSaldo() << " fichas\n"
              << "Fichas gastas: " << exec.fichasGastas() << "\n"
              << "Defensores posicionados: " << exec.posicionados()
              << " (comandos recusados: " << exec.recusados() << ")\n"
              << "Defensores sobreviventes: " << sobreviventes << "\n"
              << "Inimigos restantes no tabuleiro: " << exec.contarInimigos() << "\n";

        ResultadoHeadless r;
        r.ok = true;
        r.resultado = resultado;
        return r;
    }

    ResultadoHeadless erro(std::ostream& saida, const std::string& mensagem) {
        saida << "\n=== RESULTADO ===\nRESULTADO: ERRO\nMotivo: " << mensagem << "\n";
        ResultadoHeadless r;
        r.ok = false;
        r.resultado = "ERRO";
        r.mensagem = mensagem;
        return r;
    }
}

std::string ExecutorHeadless::s_caminhoSaida; 

const std::string& ExecutorHeadless::getCaminhoSaida() {
    return s_caminhoSaida;
}

ResultadoHeadless ExecutorHeadless::executar(std::istream& entrada, std::ostream& saida) {
    saida << "=== TOWER DEFENSE UFV - MODO HEADLESS ===\n";

    Configuracao cfg;
    try {
        cfg = ler(entrada);
    } catch (const std::exception& e) {
        return erro(saida, std::string("arquivo de entrada inválido, ") + e.what());
    }

    try {
        return simular(cfg, saida);
    } catch (const std::exception& e) {
        return erro(saida, std::string("falha durante a execução: ") + e.what());
    }
}

ResultadoHeadless ExecutorHeadless::executar(const std::string& caminhoEntrada,
                                             const std::string& caminhoSaida) {
    std::ifstream entrada(caminhoEntrada);
    if (!entrada) {
        ResultadoHeadless r;
        r.resultado = "ERRO";
        r.mensagem = "não foi possível abrir " + caminhoEntrada;
        return r;
    }

    // Cria a pasta do arquivo de saída, se ainda não existir
    const std::filesystem::path destino(caminhoSaida);
    if (destino.has_parent_path()) {
        std::error_code ec;
        std::filesystem::create_directories(destino.parent_path(), ec);
    }

        std::ofstream saida(caminhoSaida);
    if (!saida) {
        ResultadoHeadless r;
        r.resultado = "ERRO";
        r.mensagem = "não foi possível gravar " + caminhoSaida;
        return r;                       // caminhoSaida vazio: nada foi gerado
    }

    ResultadoHeadless r = executar(entrada, saida);
    saida.close();
    s_caminhoSaida = caminhoSaida;
    return r;
}
