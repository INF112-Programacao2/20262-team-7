#ifndef ASSET_NAO_ENCONTRADO_EXCEPTION_H
#define ASSET_NAO_ENCONTRADO_EXCEPTION_H

#include <stdexcept>
#include <string>

// Lançada quando um ativo não pode ser encontrado
class AssetNaoEncontradoException : public std::runtime_error {
public:
    explicit AssetNaoEncontradoException(const std::string& caminho)
        : std::runtime_error("Falha ao carregar o ativo: " + caminho) {}
};

#endif