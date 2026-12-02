CXX      = g++
CXXFLAGS = -std=c++17 -Iinclude -Isrc -Wall -Wextra
LDFLAGS  = -lsfml-graphics -lsfml-window -lsfml-system

# --- O que entra no build da interface ---
# Escolha o teste:  make TESTE=1   (so o mapa)
#                   make TESTE=2   (mapa + personagens parados)
TESTE     ?= 2
TESTE_SRC = testes/interface/teste$(TESTE)_interface.cpp
SRC_FILES = $(shell find src -type f -name '*.cpp')
FONTES    = $(TESTE_SRC) $(SRC_FILES)
HEADERS   = $(shell find include src -type f -name '*.h')

# Objetos ficam em build/interface (nao poluem src/)
BUILD   = build/interface
OBJETOS = $(FONTES:%.cpp=$(BUILD)/%.o)
EXEC    = $(BUILD)/exec_interface_teste$(TESTE)

all: interface

# compila e roda (a partir da raiz, para 'assets/...' funcionar)
interface: $(EXEC)
	./$(EXEC)

$(EXEC): $(OBJETOS)
	$(CXX) $(OBJETOS) -o $@ $(LDFLAGS)

# mexeu em qualquer .h -> recompila os .o
$(BUILD)/%.o: %.cpp $(HEADERS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf build

.PHONY: all interface clean