#ifndef TUTOR_H
#define TUTOR_H

enum { TOTAL_MODULOS = 3, DESAFIOS = 3 };

typedef struct { const char *texto, *dica, *explicacao; int correta; } Questao;
typedef struct { const char *nome; Questao questoes[DESAFIOS]; } Modulo;
typedef struct { int modulo, etapa, erros, pontos; } Sessao;
typedef enum { INVALIDA, PISTA, ACERTO, FIM } Resultado;

extern const Modulo modulos[TOTAL_MODULOS];

Resultado responder(Sessao *sessao, int alternativa);

#endif
