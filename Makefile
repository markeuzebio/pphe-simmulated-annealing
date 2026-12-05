CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Iheader
DEPFLAGS := -MMD -MP

SRC_DIR := src
OBJ_DIR := bin/obj
BIN     := pphe

SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

# Instancia default usada para depuração
INST ?= ./instances/BrazilInstance1.xml

.PHONY: all run clean

all: $(BIN)

# Ligação: junta os .o no executável
$(BIN): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

# Compilação: cada .cpp de src/ vira um .o em bin/obj/
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Uso: make run INST=caminho/da/instancia.xml
run: $(BIN)
	./$(BIN) $(INST)

clean:
	rm -rf $(OBJ_DIR) $(BIN)

# Recompila automaticamente quando um .hpp muda
-include $(DEPS)
