#include "tutor.h"

const Modulo modulos[TOTAL_MODULOS] = {
    {"Operadores e expressões", {
        {"Quanto vale 2 + 3 * 4 em C?\n1) 20   2) 14   3) 24",
         "Resolva a multiplicação primeiro.", "3 * 4 resulta em 12. Somando 2, obtemos 14.", 2},
        {"Com a e b do tipo int, quanto vale 7 / 2 em C?\n1) 3.5   2) 3   3) 4",
         "A divisão entre inteiros descarta a parte fracionária.", "A divisão inteira trunca o resultado: 7 / 2 vale 3.", 2},
        {"Quanto vale 10 % 3 em C?\n1) 1   2) 3   3) 0",
         "O operador % devolve o resto da divisão.", "10 dividido por 3 dá 3 e sobra 1.", 1}}},
    {"Condicionais", {
        {"Se idade vale 18, qual expressão em C aceita a maioridade inclusive aos 18?\n1) idade > 18   2) idade < 18   3) idade >= 18",
         "O limite 18 também precisa ser aceito.", "O operador >= inclui o próprio limite.", 3},
        {"Com x = 5, qual condição é verdadeira?\n1) x > 3 && x < 4   2) x > 3 || x < 4   3) !(x == 5)",
         "Com ||, basta uma das partes ser verdadeira.", "x > 3 é verdadeiro, então a expressão com || é verdadeira.", 2},
        {"O que imprime: if (0) printf(\"A\"); else printf(\"B\");\n1) A   2) B   3) AB",
         "Em C, o valor 0 é tratado como falso.", "0 é falso, então o programa executa o else e imprime B.", 2}}},
    {"Laços de repetição", {
        {"Quantas vezes o corpo de for (int i=0; i<3; i++) é executado?\n1) 3   2) 2   3) 4",
         "Liste os valores de i antes que a condição fique falsa.", "O corpo é executado com i igual a 0, 1 e 2.", 1},
        {"Com n = 5, quantas vezes executa while (n > 0) n = n - 2; ?\n1) 2   2) 3   3) 5",
         "Anote o valor de n antes de cada teste da condição.", "n vale 5, 3 e 1 antes de cada execução; depois vale -1 e o laço para.", 2},
        {"Qual laço executa o corpo pelo menos uma vez, mesmo com a condição falsa?\n1) for   2) while   3) do-while",
         "Procure o laço que testa a condição no final.", "O do-while executa o corpo e só depois testa a condição.", 3}}}
};

int iniciar_modulo(Sessao *sessao, int numero)
{
    if (numero < 1 || numero > TOTAL_MODULOS) return 0;
    *sessao = (Sessao){.modulo = numero - 1};
    return 1;
}

Resultado responder(Sessao *sessao, int alternativa)
{
    if (sessao->etapa >= DESAFIOS) return FIM;
    if (alternativa < 1 || alternativa > 3) return INVALIDA;
    if (alternativa != modulos[sessao->modulo].questoes[sessao->etapa].correta) {
        sessao->erros = 1;
        return PISTA;
    }
    if (!sessao->erros) sessao->pontos++;
    sessao->etapa++;
    sessao->erros = 0;
    return ACERTO;
}
