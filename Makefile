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
# Os valores padrão garantem que os dois argumentos sempre sejam passados, na ordem certa.
ALFA    ?= 0.2
SEMENTE ?= 1

run: $(BIN)
	./$(BIN) $(INST) $(ALFA) $(SEMENTE)

# Testes: cada arquivo teste/xxx.cpp vira bin/xxx e é executado por "make teste"
TESTES := $(patsubst teste/%.cpp,bin/%,$(wildcard teste/*.cpp))

teste: $(TESTES)
	@for t in $(TESTES); do echo "== $$t"; ./$$t || exit 1; done

$(TESTES): bin/%: teste/%.cpp $(filter-out $(OBJ_DIR)/main.o,$(OBJS))
	$(CXX) $(CXXFLAGS) $^ -o $@

clean:
	rm -rf $(OBJ_DIR) $(BIN) $(TESTES)

# Recompila automaticamente quando um .hpp muda
-include $(DEPS)
