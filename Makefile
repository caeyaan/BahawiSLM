CC ?= cc
CFLAGS ?= -std=c23 -Wall -Wextra -Wno-unused-parameter
SRC_TRAINER := src/trainer.c
BIN_TRAINER := build/BahawiSLM
SRC_INFERENCE := src/inference.c src/cli.c
BIN_INFERENCE := build/BahawiCLI

.PHONY: all run clean

all: $(BIN_TRAINER)

$(BIN_TRAINER): $(SRC_TRAINER) | build
	$(CC) $(CFLAGS) -o $@ $(SRC_TRAINER)
$(BIN_INFERENCE): $(SRC_INFERENCE) | build
	$(CC) $(CFLAGS) -o $@ $(SRC_INFERENCE)

build:
	mkdir -p build

clean:
	rm -rf build
