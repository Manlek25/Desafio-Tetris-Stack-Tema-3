#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 5  // tamanho fixo da fila

// Estrutura que representa uma peça do Tetris
typedef struct {
    int id;
    char tipo; // 'I', 'O', 'T', 'L', etc.
} Peca;

// Estrutura da fila
typedef struct {
    Peca pecas[MAX];
    int frente;
    int tras;
    int quantidade;
} Fila;

// Funções da fila
void inicializarFila(Fila *f) {
    f->frente = 0;
    f->tras = -1;
    f->quantidade = 0;
}

int filaCheia(Fila *f) {
    return f->quantidade == MAX;
}

int filaVazia(Fila *f) {
    return f->quantidade == 0;
}

void enfileirar(Fila *f, Peca nova) {
    if (filaCheia(f)) {
        printf("\n⚠️ A fila está cheia! Não é possível adicionar mais peças.\n");
        return;
    }

    f->tras = (f->tras + 1) % MAX;
    f->pecas[f->tras] = nova;
    f->quantidade++;
    printf("\n✅ Peça '%c' (ID %d) adicionada à fila.\n", nova.tipo, nova.id);
}

void desenfileirar(Fila *f) {
    if (filaVazia(f)) {
        printf("\n⚠️ A fila está vazia! Nenhuma peça para jogar.\n");
        return;
    }

    Peca removida = f->pecas[f->frente];
    f->frente = (f->frente + 1) % MAX;
    f->quantidade--;
    printf("\n🎮 Peça jogada: '%c' (ID %d)\n", removida.tipo, removida.id);
}

void exibirFila(Fila *f) {
    if (filaVazia(f)) {
        printf("\n[Fila vazia]\n");
        return;
    }

    printf("\n📦 Fila de peças futuras:\n");
    int i, idx;
    for (i = 0; i < f->quantidade; i++) {
        idx = (f->frente + i) % MAX;
        printf("→ Peça %d: Tipo '%c' | ID %d\n", i + 1, f->pecas[idx].tipo, f->pecas[idx].id);
    }
}

int main() {
    Fila fila;
    inicializarFila(&fila);

    // Inicialização com 5 peças fixas
    Peca iniciais[5] = {
        {1, 'I'},
        {2, 'O'},
        {3, 'T'},
        {4, 'L'},
        {5, 'Z'}
    };

    for (int i = 0; i < 5; i++) {
        enfileirar(&fila, iniciais[i]);
    }

    int opcao;
    do {
        printf("\n===== MENU TETRIS STACK =====\n");
        printf("1. Jogar uma peça (remover da frente)\n");
        printf("2. Adicionar nova peça (inserir no final)\n");
        printf("3. Exibir fila de peças\n");
        printf("0. Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        if (opcao == 1) {
            desenfileirar(&fila);
        } 
        else if (opcao == 2) {
            if (!filaCheia(&fila)) {
                Peca nova;
                printf("Digite o ID da nova peça: ");
                scanf("%d", &nova.id);
                printf("Digite o tipo da nova peça (I, O, T, L, Z): ");
                scanf(" %c", &nova.tipo);
                enfileirar(&fila, nova);
            } else {
                printf("\n⚠️ A fila está cheia! Remova uma peça antes de adicionar outra.\n");
            }
        } 
        else if (opcao == 3) {
            exibirFila(&fila);
        } 
        else if (opcao == 0) {
            printf("\nEncerrando o programa...\n");
        } 
        else {
            printf("\nOpção inválida!\n");
        }

    } while (opcao != 0);

    return 0;
}