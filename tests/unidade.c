#include "tutor.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    Sessao s = {0};
    assert(responder(&s, 0) == INVALIDA && responder(&s, 4) == INVALIDA);
    assert(s.etapa == 0 && s.pontos == 0 && s.erros == 0);
    puts("U01 OK - limites inválidos preservam o estado");
    assert(responder(&s, 1) == PISTA && responder(&s, 3) == PISTA);
    assert(s.etapa == 0 && s.pontos == 0 && s.erros == 1);
    puts("U02 OK - erros repetidos mantêm o desafio");
    assert(responder(&s, 2) == ACERTO);
    assert(s.etapa == 1 && s.pontos == 0 && s.erros == 0);
    puts("U03 OK - recuperação avança sem ponto");
    assert(responder(&s, 2) == ACERTO && s.pontos == 1);
    assert(responder(&s, 1) == ACERTO && s.pontos == 2 && s.etapa == DESAFIOS);
    puts("U04 OK - acertos seguintes pontuam individualmente");
    assert(responder(&s, 1) == FIM && s.etapa == DESAFIOS && s.pontos == 2);
    puts("U05 OK - sessão concluída preserva o resultado");
    return 0;
}
