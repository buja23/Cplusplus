# ============================================================================
# MAKEFILE: Compilação de Processador de Dados em C++17
# ============================================================================
# 
# USO:
#   make                # Compila o projeto
#   make run            # Compila e executa
#   make clean          # Remove arquivos compilados
#   make rebuild        # Limpa e recompila
#
# NOTAS DE COMPILAÇÃO:
#   -std=c++17          # C++17 Standard (requerido para algumas features)
#   -O3                 # Optimização máxima para performance
#   -Wall -Wextra       # Ativa todos os warnings
#   -I./include         # Diretório de includes
#
# ============================================================================

# Compilador
CXX := g++

# Diretórios
SRC_DIR := src
INCLUDE_DIR := include
BUILD_DIR := build
BIN_DIR := bin

# Flags de compilação
CXXFLAGS := -std=c++17 -Wall -Wextra -Werror -O3 -march=native
CPPFLAGS := -I./$(INCLUDE_DIR)
LDFLAGS :=

# Encontra todos os arquivos .cpp
SOURCES := $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS := $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(SOURCES))

# Nome do executável
TARGET := $(BIN_DIR)/data_processor

# Phony targets (não são arquivos reais)
.PHONY: all run clean rebuild help

# ============================================================================
# REGRAS PRINCIPAIS
# ============================================================================

# Alvo padrão: compila o programa
all: $(TARGET)

# Link do executável
$(TARGET): $(OBJECTS) | $(BIN_DIR)
	@echo "🔗 Linkando: $@"
	$(CXX) $(CXXFLAGS) $(LDFLAGS) $^ -o $@
	@echo "✅ Build completo! Executable: $@"

# Compilação de arquivos .cpp
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	@echo "📝 Compilando: $<"
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

# Cria diretórios necessários
$(BUILD_DIR) $(BIN_DIR):
	@mkdir -p $@

# ============================================================================
# REGRAS AUXILIARES
# ============================================================================

# Executa o programa compilado
run: all
	@echo "🚀 Executando: $(TARGET)"
	@$(TARGET)

# Limpa arquivos compilados
clean:
	@echo "🧹 Limpando arquivos compilados..."
	@rm -rf $(BUILD_DIR) $(BIN_DIR)
	@echo "✅ Limpeza concluída"

# Reconstrói desde zero
rebuild: clean all
	@echo "🔄 Rebuild completo realizado"

# Mostra ajuda
help:
	@echo ""
	@echo "╔════════════════════════════════════════════════════╗"
	@echo "║        MAKEFILE - Data Processor em C++17          ║"
	@echo "╚════════════════════════════════════════════════════╝"
	@echo ""
	@echo "Targets disponíveis:"
	@echo "  make all      - Compila o projeto (padrão)"
	@echo "  make run      - Compila e executa"
	@echo "  make clean    - Remove arquivos compilados"
	@echo "  make rebuild  - Limpa e recompila"
	@echo "  make help     - Mostra esta mensagem"
	@echo ""
	@echo "Exemplos:"
	@echo "  $$ make"
	@echo "  $$ make run"
	@echo "  $$ make clean && make"
	@echo ""

# ============================================================================
# INFO SOBRE COMPILAÇÃO
# ============================================================================

# Exibe informações de build (debug)
info:
	@echo ""
	@echo "╔════════════════════════════════════════════════════╗"
	@echo "║           INFORMAÇÕES DE BUILD                    ║"
	@echo "╚════════════════════════════════════════════════════╝"
	@echo ""
	@echo "CXX:        $(CXX)"
	@echo "CXXFLAGS:   $(CXXFLAGS)"
	@echo "CPPFLAGS:   $(CPPFLAGS)"
	@echo ""
	@echo "Arquivos fonte:"
	@for file in $(SOURCES); do echo "  $$file"; done
	@echo ""
	@echo "Target:     $(TARGET)"
	@echo ""

# Regra padrão para quando nenhum alvo é especificado
# (não precisa, pois 'all' está definido como .PHONY)

# ============================================================================
# NOTAS TÉCNICAS
# ============================================================================
# 
# COMPILAÇÃO C++17:
# -std=c++17: Requerido para std::optional, structured bindings, etc.
# 
# OTIMIZAÇÕES:
# -O3:         Máxima otimização (pode aumentar tempo de compilação)
# -march=native: Otimiza para CPU local (não portable)
# 
# FLAGS DE SEGURANÇA (remover em release optimization):
# -Wall:       Todos os warnings
# -Wextra:     Warnings extras
# -Werror:     Trata warnings como erros
# 
# ESTRUTURA:
# build/       - Arquivos objeto (intermediários)
# bin/         - Executáveis finais
# include/     - Headers (.hpp)
# src/         - Sources (.cpp)
#
# ============================================================================
