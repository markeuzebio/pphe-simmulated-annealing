CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Iheader
DEPFLAGS := -MMD -MP

SRC_DIR := src
OBJ_DIR := bin/obj
BIN     := bin/pphe

SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

.PHONY: all run teste clean

all: $(BIN)

# Ligação: junta os .o no executável
$(BIN): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

# Compilação: cada .cpp de src/ vira um .o em bin/obj/
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Uso: make run INST=caminho/da/instancia.xml [ALFA=0.2] [SEMENTE=1]
run: $(BIN)
	./$(BIN) $(INST) $(ALFA) $(SEMENTE)

# Testes da função de avaliação (casos pequenos, conferidos à mão)
teste: bin/teste_avaliacao
	./bin/teste_avaliacao

bin/teste_avaliacao: teste/teste_avaliacao.cpp $(filter-out $(OBJ_DIR)/main.o,$(OBJS))
	$(CXX) $(CXXFLAGS) $^ -o $@

clean:
	rm -rf $(OBJ_DIR) $(BIN) bin/teste_avaliacao

# Recompila automaticamente quando um .hpp muda
-include $(DEPS)
