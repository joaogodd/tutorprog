#include "tutor.h"
#include <stdio.h>
#include <string.h>

int main(void)
{
    Sessao sessao = {0};
    char entrada[64];
    puts("TutorProg | Fundamentos de programação em C");
    puts("Escolha 1, 2 ou 3. Cada acerto na primeira tentativa vale um ponto.");
    while (sessao.etapa < TOTAL) {
        const Questao *questao = &trilha[sessao.etapa];
        printf("\nDesafio %d/%d\n%s\n> ", sessao.etapa + 1, TOTAL, questao->texto);
        fflush(stdout);
        if (!fgets(entrada, sizeof entrada, stdin)) {
            puts("\nSessão encerrada.");
            return 0;
        }
        int longa = !strchr(entrada, '\n') && !feof(stdin);
        if (longa) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
        }
        entrada[strcspn(entrada, "\r\n")] = '\0';
        int alternativa = !longa && strlen(entrada) == 1 ? entrada[0] - '0' : 0;
        Resultado resultado = responder(&sessao, alternativa);
        if (resultado == INVALIDA) puts("Entrada inválida. Digite 1, 2 ou 3.");
        else if (resultado == PISTA) printf("Tente novamente. Pista: %s\n", questao->dica);
        else printf("Correto! %s\n", questao->explicacao);
    }
    printf("\nTrilha concluída. Acertos na primeira tentativa: %d/%d\n", sessao.pontos, TOTAL);
    return 0;
}
