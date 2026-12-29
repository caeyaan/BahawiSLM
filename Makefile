CC ?= cc
CFLAGS ?= -std=c23 -Wall -Wextra -Wno-unused-parameter
SRC := $(wildcard src/*.c)
BIN := build/BahawiSLM

.PHONY: all run clean

all: $(BIN)

$(BIN): $(SRC) | build
	$(CC) $(CFLAGS) -o $@ $(SRC)

build:
	mkdir -p build

run: $(BIN)
	./$(BIN)

clean:
	rm -rf build
