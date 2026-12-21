#include "tutor.h"

const Questao trilha[TOTAL] = {
    {"Quanto vale 2 + 3 * 4 em C?\n1) 20   2) 14   3) 24",
     "Resolva a multiplicação primeiro.", "3 * 4 resulta em 12. Somando 2, obtemos 14.", 2},
    {"Se idade vale 18, qual expressão em C aceita a maioridade inclusive aos 18?\n1) idade > 18   2) idade < 18   3) idade >= 18",
     "O limite 18 também precisa ser aceito.", "O operador >= inclui o próprio limite.", 3},
    {"Quantas vezes o corpo de for (int i=0; i<3; i++) é executado?\n1) 3   2) 2   3) 4",
     "Liste os valores de i antes que a condição fique falsa.", "O corpo é executado com i igual a 0, 1 e 2.", 1}
};

Resultado responder(Sessao *sessao, int alternativa)
{
    if (sessao->etapa >= TOTAL) return FIM;
    if (alternativa < 1 || alternativa > 3) return INVALIDA;
    if (alternativa != trilha[sessao->etapa].correta) {
        sessao->erros = 1;
        return PISTA;
    }
    if (!sessao->erros) sessao->pontos++;
    sessao->etapa++;
    sessao->erros = 0;
    return ACERTO;
}
