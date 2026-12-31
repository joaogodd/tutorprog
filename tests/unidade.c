#include "tutor.h"
#include <assert.h>
#include <stdio.h>

static void testar_regras_de_resposta(void)
{
    Sessao s = {0};
    assert(iniciar_modulo(&s, 1));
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
}

static void testar_escolha_de_modulo(void)
{
    Sessao s = {.modulo = 1, .etapa = 2, .erros = 1, .pontos = 2};
    assert(!iniciar_modulo(&s, 0) && !iniciar_modulo(&s, TOTAL_MODULOS + 1) && !iniciar_modulo(&s, -1));
    assert(s.modulo == 1 && s.etapa == 2 && s.erros == 1 && s.pontos == 2);
    puts("U06 OK - módulo inexistente é recusado sem alterar a sessão (issue: módulo 4)");
    assert(iniciar_modulo(&s, TOTAL_MODULOS));
    assert(s.modulo == TOTAL_MODULOS - 1 && s.etapa == 0 && s.erros == 0 && s.pontos == 0);
    puts("U07 OK - novo módulo começa com placar zerado (issue: placar acumulado)");
}

static void testar_gabaritos(void)
{
    for (int m = 1; m <= TOTAL_MODULOS; m++) {
        Sessao s = {0};
        assert(iniciar_modulo(&s, m));
        for (int d = 0; d < DESAFIOS; d++) {
            int correta = modulos[m - 1].questoes[d].correta;
            assert(correta >= 1 && correta <= 3);
            assert(responder(&s, correta) == ACERTO);
        }
        assert(s.pontos == DESAFIOS);
    }
    puts("U08 OK - todos os gabaritos são alternativas válidas e pontuam");
}

int main(void)
{
    testar_regras_de_resposta();
    testar_escolha_de_modulo();
    testar_gabaritos();
    return 0;
}
