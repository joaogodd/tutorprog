CC = gcc
FLAGS = -std=c17 -Wall -Wextra -Wpedantic -Werror -Isrc

.PHONY: test clean

test: | build
	$(CC) $(FLAGS) tests/unidade.c src/tutor.c -o build/unidade
	./build/unidade

build:
	mkdir -p build

clean:
	rm -rf build
