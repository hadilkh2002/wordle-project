# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -I./src

# Directories
SRC_DIR = src
BIN_DIR = bin

# Executables
GAME = $(BIN_DIR)/main_game
SOLVER = $(BIN_DIR)/solver

# Default target
all: $(GAME) $(SOLVER)

# Build main_game
$(GAME): $(SRC_DIR)/main_game.c $(SRC_DIR)/wordle.c $(SRC_DIR)/utils.c
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^

# Build solver
$(SOLVER): $(SRC_DIR)/solver.c $(SRC_DIR)/wordle.c $(SRC_DIR)/utils.c
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^

# Run the game
run: $(GAME)
	@./$(GAME)

# Run the solver
solve: $(SOLVER)
	@./$(SOLVER)

# Clean up
clean:
	@rm -f $(BIN_DIR)/*

.PHONY: all run solve clean

