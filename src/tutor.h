#ifndef TUTOR_H
#define TUTOR_H
enum { TOTAL = 3 };
typedef struct { int etapa, erros, pontos; } Sessao;
typedef enum { INVALIDA, PISTA, ACERTO, FIM } Resultado;
typedef struct { const char *texto, *dica, *explicacao; int correta; } Questao;
extern const Questao trilha[TOTAL];
Resultado responder(Sessao *sessao, int alternativa);
#endif
