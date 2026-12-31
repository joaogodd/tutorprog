#include "tutor.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

enum { TAMANHO_ENTRADA = 64, FIM_DA_ENTRADA = -2, ENTRADA_INVALIDA = -1 };

/* Lê uma linha e descarta o excedente de linhas longas.
   Devolve o dígito digitado, ENTRADA_INVALIDA ou FIM_DA_ENTRADA. */
static int ler_digito(void)
{
    char entrada[TAMANHO_ENTRADA];
    if (!fgets(entrada, sizeof entrada, stdin)) return FIM_DA_ENTRADA;
    if (!strchr(entrada, '\n') && !feof(stdin)) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
        return ENTRADA_INVALIDA;
    }
    entrada[strcspn(entrada, "\r\n")] = '\0';
    if (strlen(entrada) != 1 || !isdigit((unsigned char)entrada[0])) return ENTRADA_INVALIDA;
    return entrada[0] - '0';
}

static int perguntar(const char *texto)
{
    printf("%s\n> ", texto);
    fflush(stdout);
    return ler_digito();
}

static void mostrar_devolutiva(Resultado resultado, const Questao *questao)
{
    if (resultado == INVALIDA) puts("Entrada inválida. Digite 1, 2 ou 3.");
    else if (resultado == PISTA) printf("Tente novamente. Pista: %s\n", questao->dica);
    else printf("Correto! %s\n", questao->explicacao);
}

static int escolher_modulo(void)
{
    puts("\nMódulos disponíveis:");
    for (int i = 0; i < TOTAL_MODULOS; i++) printf("%d) %s\n", i + 1, modulos[i].nome);
    return perguntar("Escolha um módulo (0 para sair)");
}

/* Conduz os três desafios do módulo. Devolve 0 se a entrada terminar no meio. */
static int jogar_modulo(Sessao *sessao)
{
    const Modulo *modulo = &modulos[sessao->modulo];
    printf("\nMódulo: %s\n", modulo->nome);
    puts("Escolha 1, 2 ou 3. Cada acerto na primeira tentativa vale um ponto.");
    while (sessao->etapa < DESAFIOS) {
        const Questao *questao = &modulo->questoes[sessao->etapa];
        printf("\nDesafio %d/%d\n", sessao->etapa + 1, DESAFIOS);
        int alternativa = perguntar(questao->texto);
        if (alternativa == FIM_DA_ENTRADA) return 0;
        mostrar_devolutiva(responder(sessao, alternativa), questao);
    }
    printf("\nMódulo concluído. Acertos na primeira tentativa: %d/%d\n", sessao->pontos, DESAFIOS);
    return 1;
}

int main(void)
{
    Sessao sessao = {0};
    puts("TutorProg | Fundamentos de programação em C");
    for (;;) {
        int escolha = escolher_modulo();
        if (escolha == FIM_DA_ENTRADA) break;
        if (escolha == 0) {
            puts("Até a próxima!");
            return 0;
        }
        if (!iniciar_modulo(&sessao, escolha)) puts("Módulo inválido. Digite um número da lista.");
        else if (!jogar_modulo(&sessao)) break;
    }
    puts("\nSessão encerrada.");
    return 0;
}
