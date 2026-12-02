#ifndef IMAGEM_NAO_ENCONTRADA_EXCEPTION_H
#define IMAGEM_NAO_ENCONTRADA_EXCEPTION_H

#include <stdexcept>
#include <string>

// Lançada quando uma imagem (textura) não pode ser carregada do disco
class ImagemNaoEncontradaException : public std::runtime_error {
public:
    explicit ImagemNaoEncontradaException(const std::string& caminho)
        : std::runtime_error("Falha ao carregar a imagem: " + caminho) {}
};

#endif