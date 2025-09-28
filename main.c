#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>

#define UPDATE 300
#define ROWS 10
#define COLS 10

#define NONE 0
#define SAND 1

void printMatrix(int** matrix) {
    printf("\033[H");  
    int i,j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (matrix[i][j] == NONE) {
                printf("\033[48;5;236m  \033[0m");
            } else if (matrix[i][j] == SAND) {
                printf("\033[48;5;226m  \033[0m");
            } else {
                printf("\033[48;5;16m  \033[0m");
            }
        }
        printf("\n");
    }
}

void placeSandBlock(int** mat) {
    int x, y;
    printMatrix(mat);

    do {
        printf("Insert the x coordinate (0 to %d): ", COLS - 1);
        scanf("%d", &x);
        printf("Insert the y coordinate (0 to %d): ", ROWS - 1);
        scanf("%d", &y);

        if (x < 0 || x >= COLS || y < 0 || y >= ROWS) {
            printf("Coordinates out of bounds! Please try again.\n");
        }
    } while (x < 0 || x >= COLS || y < 0 || y >= ROWS);

    mat[y][x] = SAND;
}

void handleSand(int** mat, int i, int j) {
    if (mat[i][j] != SAND)
        return;

    if (i + 1 < ROWS && mat[i + 1][j] == NONE) {
        mat[i][j] = NONE;
        mat[i + 1][j] = SAND;
        return;
    } else if (i + 1 < ROWS && j + 1 < COLS && mat[i + 1][j] == SAND && mat[i + 1][j + 1] == NONE) {
        mat[i][j] = NONE;
        mat[i + 1][j + 1] = SAND;
        return;
    } else if (i + 1 < ROWS && j - 1 >= 0 && mat[i + 1][j] == SAND && mat[i + 1][j - 1] == NONE) {
        mat[i][j] = NONE;
        mat[i + 1][j - 1] = SAND;
        return;
    }
}

void update(int** mat) {
	int i,j;
    for (i = ROWS - 2; i >= 0; i--) {
        for (j = 0; j < COLS; j++) {
            handleSand(mat, i, j);
        }
    }
}

void loop(int **mat) {
    system("cls"); 
    printf("\033[2J");
    while (1) {
        printMatrix(mat);

        printf("Press [P] to place a sand block:\n");
        printf("Press [ESC] to exit:\n");

        if (_kbhit()) {
            int selection = _getch();

            if (selection == 'P' || selection == 'p') {
                placeSandBlock(mat);
            } else if (selection == 27) {
                break;
            }
        }

        update(mat);
        Sleep(UPDATE);
    }
}

int main(void) {
    int** mat = calloc(ROWS, sizeof(int*));
    int i,j;
    if (mat == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    for (i = 0; i < ROWS; i++) {
        mat[i] = calloc(COLS, sizeof(int));
        if (mat[i] == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            for (j = 0; j < i; j++) free(mat[j]);
            free(mat);
            return 1;
        }
    }

    loop(mat);

    for (i = 0; i < ROWS; i++) {
        free(mat[i]);
    }
    free(mat);

    return 0;
}

