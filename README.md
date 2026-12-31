# TutorProg

Tutor em Programação para iniciantes em C. O aluno escolhe um módulo (Operadores e expressões, Condicionais ou Laços de repetição) e resolve três desafios de múltipla escolha. Errou: recebe uma pista e tenta de novo. Acertou: recebe a explicação e avança. Cada acerto na primeira tentativa vale um ponto.

Projeto prático da disciplina de **Qualidade de Software** (Ciência da Computação, IFS Campus Itabaiana).

## Equipe

| Integrante | Principais contribuições |
|---|---|
| João Gabriel de Oliveira Deus | Configuração do repositório, motor de tutoria, testes unitários, interface de terminal |
| Matheus Almeida Ladislau | Testes de aceitação e cobertura, análise estática, CI, painel de métricas, módulos de conteúdo |
| Jefferson Pablo Nunes Santos | Refatoração guiada por métricas, correção de defeitos, testes dos módulos, relatório e dossiê INPI |

## Executar (Linux ou WSL)

```bash
sudo apt install -y build-essential python3 cppcheck && pip install lizard
make            # compila
./build/tutor   # joga
```

## Comandos de qualidade

| Comando | O que faz |
|---|---|
| `make check` | Análise estática (gcc -fanalyzer + cppcheck), limite de complexidade, 8 testes unitários, 8 testes de aceitação e cobertura gcov |
| `make metricas VERSAO=vX DEFEITOS=N` | Acrescenta uma linha ao painel `metricas/historico.csv` |
| `make hash` | Gera o pacote reprodutível do código-fonte e o resumo SHA-256/SHA-512 em `docs/inpi/` |

## Documentação

- `docs/relatorio_qs.pdf`: relatório de conformidade (Fases 1 a 5)
- `docs/inpi/`: resumo hash, relatório descritivo técnico e declaração de autoria
- `evidencias/`: saídas registradas dos testes
- `CONTRIBUTING.md`: padrões de código, GitFlow e regras de revisão
