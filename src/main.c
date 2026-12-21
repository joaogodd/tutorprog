#include "tutor.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    Sessao sessao = {0};
    char entrada[64];
    puts("TutorProg | Fundamentos de programação em C");
    for (;;) {
        puts("\nMódulos disponíveis:");
        for (int i = 0; i < TOTAL_MODULOS; i++) printf("%d) %s\n", i + 1, modulos[i].nome);
        printf("Escolha um módulo (0 para sair)\n> ");
        fflush(stdout);
        if (!fgets(entrada, sizeof entrada, stdin)) {
            puts("\nSessão encerrada.");
            return 0;
        }
        if (entrada[0] == '0') break;
        int escolha = atoi(entrada);
        if (escolha < 1) {
            puts("Módulo inválido.");
            continue;
        }
        sessao.modulo = escolha - 1;
        sessao.etapa = 0;
        printf("\nMódulo: %s\n", modulos[sessao.modulo].nome);
        puts("Escolha 1, 2 ou 3. Cada acerto na primeira tentativa vale um ponto.");
        while (sessao.etapa < DESAFIOS) {
            const Questao *questao = &modulos[sessao.modulo].questoes[sessao.etapa];
            printf("\nDesafio %d/%d\n%s\n> ", sessao.etapa + 1, DESAFIOS, questao->texto);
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
        printf("\nMódulo concluído. Acertos na primeira tentativa: %d/%d\n", sessao.pontos, DESAFIOS);
    }
    puts("Até a próxima!");
    return 0;
}
