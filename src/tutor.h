#ifndef TUTOR_H
#define TUTOR_H

enum { TOTAL_MODULOS = 3, DESAFIOS = 3 };

typedef struct { const char *texto, *dica, *explicacao; int correta; } Questao;
typedef struct { const char *nome; Questao questoes[DESAFIOS]; } Modulo;
typedef struct { int modulo, etapa, erros, pontos; } Sessao;
typedef enum { INVALIDA, PISTA, ACERTO, FIM } Resultado;

extern const Modulo modulos[TOTAL_MODULOS];

/* Prepara a sessão para o módulo de número 1 a TOTAL_MODULOS e zera etapa, erros e pontos.
   Devolve 0, sem alterar a sessão, quando o número não corresponde a um módulo. */
int iniciar_modulo(Sessao *sessao, int numero);

/* Registra uma alternativa (1 a 3) do desafio atual e atualiza etapa, erros e pontos. */
Resultado responder(Sessao *sessao, int alternativa);

#endif
