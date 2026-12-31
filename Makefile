CC = gcc
FLAGS = -std=c17 -Wall -Wextra -Wpedantic -Werror -Isrc
SOURCES = src/main.c src/tutor.c
CPPCHECK = cppcheck --enable=warning,style,performance,portability --std=c11 \
           --inline-suppr --error-exitcode=1 --quiet -Isrc

.PHONY: all test check analyze complexidade metricas hash clean

all: build/tutor

build/tutor: $(SOURCES) src/tutor.h | build
	$(CC) $(FLAGS) $(SOURCES) -o $@

test: | build
	$(CC) $(FLAGS) tests/unidade.c src/tutor.c -o build/unidade
	./build/unidade

# Análise estática: qualquer alerta interrompe a verificação (política de dívida zero)
analyze: | build
	$(CC) $(FLAGS) -fanalyzer $(SOURCES) -o build/analisado
	$(CPPCHECK) src/

# Limite de complexidade ciclomática por função (ativado após a refatoração da v0.6)
complexidade:
	lizard -C 10 -w src/

# Testes unitários + aceitação com medição de cobertura (gcov)
check: all analyze complexidade | build
	rm -f build/*.gcda
	$(CC) $(FLAGS) --coverage -c src/tutor.c -o build/tutor.o
	$(CC) $(FLAGS) --coverage -c src/main.c -o build/main.o
	$(CC) $(FLAGS) --coverage tests/unidade.c build/tutor.o -o build/unidade
	./build/unidade
	$(CC) --coverage build/main.o build/tutor.o -o build/tutor-instrumentado
	TUTOR_BIN=./build/tutor-instrumentado python3 tests/aceitacao.py
	gcov -b -n build/main.gcno build/tutor.gcno

# Resumo digital (hash) para o registro no INPI
hash:
	bash scripts/gerar_hash.sh

# Painel de qualidade: uso -> make metricas VERSAO=v0.4 DEFEITOS=0
metricas:
	bash scripts/metricas.sh $(or $(VERSAO),dev) $(or $(DEFEITOS),0)

build:
	mkdir -p build

clean:
	rm -rf build
