/* batalha_naval_habilidades.c
 * Desafio: Nível mestre — Habilidades especiais e áreas de efeito
 * Assinado: Adison José de Deus
 * Este programa cria um tabuleiro 10x10 e três matrizes de habilidade
 * (Cone, Cruz e Octaedro), construídas dinamicamente com loops aninhados
 * e condicionais. As habilidades são aplicadas no tabuleiro, respeitando
 * os limites e preservando navios. As áreas afetadas são marcadas com 5.
 *
 * Compilar:
 * gcc batalha_naval_habilidades.c -o batalha && ./batalha
 */

#include <stdio.h>
#include <stdlib.h> // para abs()

#define BOARD_SIZE 10
#define WATER 0
#define SHIP 3
#define AFFECTED 5

#define SKILL_SIZE 5
#define SKILL_CENTER (SKILL_SIZE / 2) // centro da matriz de 5x5 é o índice 2

/* ====================== PROTÓTIPOS ====================== */
void criar_cone(int mat[SKILL_SIZE][SKILL_SIZE]);
void criar_cruz(int mat[SKILL_SIZE][SKILL_SIZE]);
void criar_octaedro(int mat[SKILL_SIZE][SKILL_SIZE]);
void sobrepor_habilidade(int board[BOARD_SIZE][BOARD_SIZE], int mat[SKILL_SIZE][SKILL_SIZE],
                         int origin_row, int origin_col);
void imprimir_tabuleiro(int board[BOARD_SIZE][BOARD_SIZE]);

/* ====================== FUNÇÃO PRINCIPAL ====================== */
int main(void) {
    int board[BOARD_SIZE][BOARD_SIZE];

    /* Inicializa o tabuleiro com água (0) */
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = WATER;
        }
    }

    /* Coloca alguns navios de exemplo (valor 3) */
    board[2][2] = SHIP;
    board[2][3] = SHIP;
    board[2][4] = SHIP;
    board[5][5] = SHIP;
    board[6][5] = SHIP;

    /* Matrizes das habilidades */
    int cone[SKILL_SIZE][SKILL_SIZE];
    int cruz[SKILL_SIZE][SKILL_SIZE];
    int octaedro[SKILL_SIZE][SKILL_SIZE];

    /* Criação dinâmica das áreas de efeito */
    criar_cone(cone);
    criar_cruz(cruz);
    criar_octaedro(octaedro);

    /* Posições das habilidades no tabuleiro */
    int origem_cone_row = 1, origem_cone_col = 2;
    int origem_cruz_row = 4, origem_cruz_col = 7;
    int origem_octa_row = 7, origem_octa_col = 3;

    /* Aplica as habilidades no tabuleiro */
    sobrepor_habilidade(board, cone, origem_cone_row, origem_cone_col);
    sobrepor_habilidade(board, cruz, origem_cruz_row, origem_cruz_col);
    sobrepor_habilidade(board, octaedro, origem_octa_row, origem_octa_col);

    /* Mostra o resultado final */
    imprimir_tabuleiro(board);

    printf("\nLegenda: 0 = Água | 3 = Navio | 5 = Área Afetada\n");

    return 0;
}

/* ====================== FUNÇÕES AUXILIARES ====================== */

/* Cria uma área em formato de cone apontando para baixo */
void criar_cone(int mat[SKILL_SIZE][SKILL_SIZE]) {
    for (int i = 0; i < SKILL_SIZE; i++) {
        for (int j = 0; j < SKILL_SIZE; j++) {
            // Expande a largura conforme desce (forma de cone)
            if (j >= SKILL_CENTER - i && j <= SKILL_CENTER + i)
                mat[i][j] = 1;
            else
                mat[i][j] = 0;
        }
    }
}

/* Cria uma área em formato de cruz */
void criar_cruz(int mat[SKILL_SIZE][SKILL_SIZE]) {
    for (int i = 0; i < SKILL_SIZE; i++) {
        for (int j = 0; j < SKILL_SIZE; j++) {
            if (i == SKILL_CENTER || j == SKILL_CENTER)
                mat[i][j] = 1;
            else
                mat[i][j] = 0;
        }
    }
}

/* Cria uma área em formato de octaedro (losango) */
void criar_octaedro(int mat[SKILL_SIZE][SKILL_SIZE]) {
    for (int i = 0; i < SKILL_SIZE; i++) {
        for (int j = 0; j < SKILL_SIZE; j++) {
            if (abs(i - SKILL_CENTER) + abs(j - SKILL_CENTER) <= SKILL_CENTER)
                mat[i][j] = 1;
            else
                mat[i][j] = 0;
        }
    }
}

/* Sobrepõe uma matriz de habilidade ao tabuleiro */
void sobrepor_habilidade(int board[BOARD_SIZE][BOARD_SIZE], int mat[SKILL_SIZE][SKILL_SIZE],
                         int origin_row, int origin_col) {
    for (int i = 0; i < SKILL_SIZE; i++) {
        for (int j = 0; j < SKILL_SIZE; j++) {
            if (mat[i][j] == 1) {
                int board_row = origin_row + (i - SKILL_CENTER);
                int board_col = origin_col + (j - SKILL_CENTER);

                // Verifica se está dentro dos limites do tabuleiro
                if (board_row >= 0 && board_row < BOARD_SIZE &&
                    board_col >= 0 && board_col < BOARD_SIZE) {
                    // Marca como afetado se não houver navio
                    if (board[board_row][board_col] != SHIP)
                        board[board_row][board_col] = AFFECTED;
                }
            }
        }
    }
}

/* Exibe o tabuleiro no console */
void imprimir_tabuleiro(int board[BOARD_SIZE][BOARD_SIZE]) {
    printf("=== TABULEIRO ===\n\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}