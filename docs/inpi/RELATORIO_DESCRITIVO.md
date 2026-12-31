# Relatório descritivo técnico: TutorProg 1.0.0

| Campo | Descrição |
|---|---|
| Título | TutorProg: Tutor em Programação |
| Versão | 1.0.0 (janeiro de 2027) |
| Campo de aplicação | Educação; ensino de programação |
| Tipo de programa | Aplicativo educacional de linha de comando |
| Linguagem | C (padrão C17). Python 3 e Shell só nos testes e scripts de apoio, fora do programa registrado |
| Ambiente | Linux ou Windows com WSL; compilador GCC; sem dependências externas em execução |
| Arquivos registrados | `src/main.c`, `src/tutor.c`, `src/tutor.h` (144 linhas físicas, 119 linhas de código) |
| Algoritmo hash | SHA-256 sobre `codigo_fonte_tutorprog_v1.0.0.tar` (ver `RESUMO_HASH.txt`) |

## Funcionamento

O programa apresenta um menu com três módulos (Operadores e expressões, Condicionais, Laços de repetição). Ao escolher um módulo, o aluno resolve três desafios de múltipla escolha sobre trechos de código C. Para cada resposta o programa emite uma de quatro devolutivas: entrada inválida (orientação de digitação, sem penalidade), resposta errada (pista específica, mantendo o desafio aberto), acerto (explicação do conceito e avanço) ou fim do módulo (placar). Depois o aluno volta ao menu e pode iniciar outro módulo ou sair.

## Lógica de tutoria

O estado do aluno é a estrutura `Sessao` (módulo, etapa, indicador de erro, pontos). `iniciar_modulo` valida o número do módulo e zera o estado. `responder` aplica a regra pedagógica central: o ponto só é concedido quando o aluno acerta sem ter errado aquele desafio; o erro marca o desafio e libera a pista; o acerto após erro permite avançar sem pontuar. O conteúdo pedagógico fica em uma tabela constante, separado da lógica, o que permite incluir módulos sem alterar as regras.
