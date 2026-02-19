#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void preencherDecrescente(int v[], int n) {
    for (int i = 0; i < n; i++) {
        v[i] = n - i;
    }
}

void bubbleSort(int v[], int n, long long *comp, long long *mov) {
    int temp;
    *comp = 0;
    *mov = 0;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            (*comp)++;
            if (v[j] > v[j + 1]) {
                temp = v[j];
                v[j] = v[j + 1];
                v[j + 1] = temp;
                (*mov)++;
            }
        }
    }
}

void selectionSort(int v[], int n, long long *comp, long long *mov) {
    int min, temp;
    *comp = 0;
    *mov = 0;

    for (int i = 0; i < n - 1; i++) {
        min = i;
        for (int j = i + 1; j < n; j++) {
            (*comp)++;
            if (v[j] < v[min]) {
                min = j;
            }
        }
        if (min != i) {
            temp = v[i];
            v[i] = v[min];
            v[min] = temp;
            (*mov)++;
        }
    }
}

void testar(int tamanho) {
    int *v = (int *)malloc(tamanho * sizeof(int));
    clock_t inicio, fim;
    double tempo;
    long long comp, mov;

    // Bubble Sort
    preencherDecrescente(v, tamanho);

    inicio = clock();
    bubbleSort(v, tamanho, &comp, &mov);
    fim = clock();

    tempo = (double)(fim - inicio) * 1000 / CLOCKS_PER_SEC;

    printf("Bubble Sort\t%d\t%.2f\t%lld\t%lld\n",
           tamanho, tempo, comp, mov);

    // Selection Sort
    preencherDecrescente(v, tamanho);

    inicio = clock();
    selectionSort(v, tamanho, &comp, &mov);
    fim = clock();

    tempo = (double)(fim - inicio) * 1000 / CLOCKS_PER_SEC;

    printf("Selection Sort\t%d\t%.2f\t%lld\t%lld\n",
           tamanho, tempo, comp, mov);

    free(v);
}

int main() {
    printf("Algoritmo\tTamanho\tTempo(ms)\tComparacoes\tMovimentacoes\n");

    testar(100);
    testar(1000);
    testar(10000);

    return 0;
}

// O Selection Sort teve melhor desempenho porque, mesmo fazendo praticamente o mesmo número de comparações que o Bubble Sort, 
// realiza muito menos trocas. Como cada troca envolve mais operações e custa mais tempo, essa redução faz diferença no tempo 
// final, principalmente quando o tamanho do vetor aumenta.
