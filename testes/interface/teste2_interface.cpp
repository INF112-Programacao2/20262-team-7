#include "../../include/core/core.h"

int main() {
    try {
        Aplicacao app(true); // mapa + personagens parados
        app.rodar();
    } catch (const ImagemNaoEncontradaException& e) {
        std::cerr << "[ERRO] " << e.what() << "\n"
                  << "Rode o programa a partir da raiz do projeto (onde fica a pasta assets/)."
                  << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "[ERRO] " << e.what() << std::endl;
        return 1;
    }
    return 0;
}