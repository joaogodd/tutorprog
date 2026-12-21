# Guia de contribuição

## 1. Padrões de codificação (Clean Code adotado pela equipe)

| # | Regra | Como é verificada |
|---|---|---|
| P1 | C17 compilando sem nenhum aviso (`-Wall -Wextra -Wpedantic -Werror`) | Compilação no `make` e no CI |
| P2 | Nomes do domínio em português e descritivos (`Sessao`, `Questao`, `responder`); constantes em `enum` com MAIÚSCULAS, sem números mágicos | Revisão do PR |
| P3 | Funções pequenas, com uma responsabilidade e complexidade ciclomática **até 10** | `lizard -C 10` |
| P4 | Separação domínio/interface: só `src/tutor.c` altera o estado pedagógico; `src/main.c` apenas lê a entrada e exibe mensagens | Revisão do PR |
| P5 | Conteúdo pedagógico (questões, pistas, explicações) em tabelas constantes, nunca espalhado pelo código | Revisão do PR |
| P6 | Comentários descrevem o contrato da função ou o porquê de uma decisão, não repetem o código | Revisão do PR |
| P7 | Toda regra nova vem com teste; todo defeito corrigido vem com teste de regressão | `make check` |
| P8 | Sem alocação dinâmica; leitura de entrada sempre limitada ao tamanho do buffer (`fgets`) | `gcc -fanalyzer` e `cppcheck` |

## 2. Fluxo de branches (GitFlow simplificado)

| Branch | Uso |
|---|---|
| `main` | Somente versões publicadas (releases com tag `vX.Y.Z`) |
| `develop` | Integração contínua; é a branch padrão do repositório |
| `feature/<assunto>` | Nova funcionalidade, criada a partir de `develop` |
| `fix/<assunto>` | Correção de defeito registrado em issue |
| `test/<assunto>`, `docs/<assunto>` | Testes ou documentação |

Ninguém envia commit direto para `develop` ou `main`: toda mudança entra por Pull Request.

## 3. Mensagens de commit

Formato `tipo: descrição no imperativo`. Tipos: `feat`, `fix`, `test`, `refactor`, `docs`, `ci`, `chore`.
Exemplo: `feat: adiciona motor de tutoria com pista e pontuação`.
## 4. Pull Requests e revisão por pares

1. Toda tarefa nasce de uma **issue** com critério de aceite.
2. O PR aponta para `develop`, cita a issue (`Resolve #N`) e preenche o checklist do modelo.
3. A `develop` é protegida: **nada entra sem Pull Request** (regra de proteção da branch).
4. O CI (`make check`) precisa estar verde antes do merge.
5. Cada PR recebe a **revisão de outro integrante**, registrada como comentário no próprio PR; um problema apontado na revisão vira issue.
6. Depois do merge, a branch é apagada.

## 5. Versões

Release = PR de `develop` para `main` + tag semântica (`v1.0.0`).
