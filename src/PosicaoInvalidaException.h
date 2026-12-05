#ifndef POSICAO_INVALIDA_EXCEPTION_H
#define POSICAO_INVALIDA_EXCEPTION_H
#include <stdexcept>
#include <string>

// Lança a exceção quando a posicao for < 0 ou maior que o proprio tabuleiro.
class PosicaoInvalidaException : public std::runtime_error {
public:
  PosicaoInvalidaException(const std::string& mensagem) : std::runtime_error(mensagem) {}
};

#endif
