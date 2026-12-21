CC = gcc
FLAGS = -std=c17 -Wall -Wextra -Wpedantic -Werror -Isrc
SOURCES = src/main.c src/tutor.c

.PHONY: all test clean

all: build/tutor

build/tutor: $(SOURCES) src/tutor.h | build
	$(CC) $(FLAGS) $(SOURCES) -o $@

test: | build
	$(CC) $(FLAGS) tests/unidade.c src/tutor.c -o build/unidade
	./build/unidade

build:
	mkdir -p build

clean:
	rm -rf build
