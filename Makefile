CC = gcc
FLAGS = -std=c17 -Wall -Wextra -Wpedantic -Werror -Isrc
SOURCES = src/main.c src/tutor.c

.PHONY: all test check clean

all: build/tutor

build/tutor: $(SOURCES) src/tutor.h | build
	$(CC) $(FLAGS) $(SOURCES) -o $@

test: | build
	$(CC) $(FLAGS) tests/unidade.c src/tutor.c -o build/unidade
	./build/unidade

# Testes unitários + aceitação com medição de cobertura (gcov)
check: all | build
	rm -f build/*.gcda
	$(CC) $(FLAGS) --coverage -c src/tutor.c -o build/tutor.o
	$(CC) $(FLAGS) --coverage -c src/main.c -o build/main.o
	$(CC) $(FLAGS) --coverage tests/unidade.c build/tutor.o -o build/unidade
	./build/unidade
	$(CC) --coverage build/main.o build/tutor.o -o build/tutor-instrumentado
	TUTOR_BIN=./build/tutor-instrumentado python3 tests/aceitacao.py
	gcov -b -n build/main.gcno build/tutor.gcno

build:
	mkdir -p build

clean:
	rm -rf build
