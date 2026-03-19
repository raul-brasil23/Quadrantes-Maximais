// Nome: Raul Brasil de Sousa

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_FILENAME 256

typedef struct {
    // Contar nível do expoente da potência de 2 (0 a 10)
    int contagemBranco [11];
    int contagemPreto [11];
} contagem;

void inicializarContagem (contagem* C) {

    for (int i = 0; i < 11; i++) {
        C -> contagemBranco[i] = 0;
        C -> contagemPreto[i] = 0;
    }
 
}

int quadrantes (int** matriz, int N, int linha, int coluna, contagem* C) {

    if (N == 1) {
        if (matriz[linha][coluna] == 1) {
            C -> contagemBranco[0] += 1;
            return 1;
        }
        else {
            C -> contagemPreto[0] += 1;
            return 0;
        }
    }

    int nivel = 0;

    int i;

    for (i = N; i > 1; i = i/2) nivel++;

    int Q1 = quadrantes (matriz, N/2, linha, coluna, C);
    int Q2 = quadrantes (matriz, N/2, linha, coluna + N/2, C);
    int Q3 = quadrantes (matriz, N/2, linha + N/2, coluna, C);
    int Q4 = quadrantes (matriz, N/2, linha + N/2, coluna + N/2, C);


    if (Q1 + Q2 + Q3 + Q4 == 4) {
        C -> contagemBranco[nivel]++;
        C -> contagemBranco[nivel-1] -= 4;
        return 1;
    }

    if (Q1 + Q2 + Q3 + Q4 == 0) {
        C -> contagemPreto[nivel]++;
        C -> contagemPreto[nivel-1] -= 4;
        return 0;
    }

    return 5;
}

int main (int argc, char* argv[]) {
    if (argc != 3) {
        printf ("Este programa exige dois argumentos: Um N sendo uma potência de 2 e no máximo 1024, e um arquivo de entrada no formato .txt\n");
        exit(1);
    }

    int N = atoi (argv[1]);

    if (N < 1 || N > 1024) return -1;

    int i, j;

    // Verificar se N é de 1 a 1024, sendo uma potência de 2
    for (i = 1; i <= 1024; i = i*2) if (i == N) break; // N é uma potência de 2 e o código pode continuar
    
    if (i == 2048) return -1; // N não é potência de 2 entre 1 e 1024


    char nome_do_arquivo[MAX_FILENAME];
    strcpy (nome_do_arquivo, argv[2]);

    FILE* entrada = fopen (nome_do_arquivo, "r"); // Para ler o arquivo de entrada
    if (!entrada) {
        fprintf(stderr, "Não foi possível abrir o arquivo %s\n", nome_do_arquivo);
        return -1;
    }

    // Alocar matriz de ordem N
    int** matriz = (int**) malloc(sizeof(int*)*N);

    for (i = 0; i < N; i++) {
        matriz[i] = (int*) malloc(sizeof(int)*N);
    }
    
    // For aninhado com for para alocar cada dígito na matriz
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            fscanf (entrada, "%1d", &matriz[i][j]);
        }
    }

    // Fechar o arquivo após utilizá-lo
    fclose (entrada);

    // Contagem de quadrante máximo
    contagem* C = (contagem*) malloc(sizeof(contagem));

    if (!C) {
        printf("Erro ao alocar memoria.\n");
        return -1;
    }

    inicializarContagem (C);

    quadrantes (matriz, N, 0, 0, C);

    int nivel = 0;
    for (i = N; i > 1; i = i/2) {
        nivel++;
    }

    int aux = N;

    FILE* saida = fopen ("saida.txt", "w");
    if (!saida) {
        fprintf(stderr, "Não foi possível escrever no arquivo %s\n", "saida.txt");
        return -1;
    }

    for (i = nivel; i >= 0 && aux >= 1; i--, aux = aux/2) {
        fprintf (saida, "%dx%d %d %d\n", aux, aux, C -> contagemBranco[i], C -> contagemPreto[i]);
    }

    fclose (saida);

    return 0;
}