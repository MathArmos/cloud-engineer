#include <stdio.h>
#include <string.h>

/* a) Estrutura para representar o medicamento */
typedef struct {
    char nome[50];
    int quantidade;
} Medicamento;

int main(void) {
    /* a) Armazenar os dados do medicamento na estrutura */
    Medicamento remedio;
    strcpy(remedio.nome, "Dipirona");
    remedio.quantidade = 10;

    printf("Antes da atualizacao:\n");
    printf("Medicamento: %s\n", remedio.nome);
    printf("Quantidade em estoque: %d\n", remedio.quantidade);

    /* b) Ponteiro que aponta para o endereco da estrutura */
    Medicamento *ptr = &remedio;

    /* c) Atualizar a quantidade via ponteiro (sem usar remedio.quantidade diretamente) */
    ptr->quantidade += 5;

    printf("\nDepois da atualizacao (via ponteiro):\n");
    printf("Medicamento: %s\n", remedio.nome);
    printf("Quantidade em estoque: %d\n", remedio.quantidade);

    return 0;
}
