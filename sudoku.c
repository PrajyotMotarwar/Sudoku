#include <stdio.h>
#include <stdbool.h>

#define SIZE 9

int sudoku_puzzle[SIZE][SIZE] = {
    {5,3,0,0,7,0,0,0,0},
    {6,0,0,1,9,5,0,0,0},
    {0,9,8,0,0,0,0,6,0},
    {8,0,0,0,6,0,0,0,3},
    {4,0,0,8,0,3,0,0,1},
    {7,0,0,0,2,0,0,0,6},
    {0,6,0,0,0,0,2,8,0},
    {0,0,0,0,1,9,0,0,5},
    {0,0,0,0,0,0,0,0,0}
};

bool possible(int row, int col, int num) {
    // Check if num is in the given row
    for (int i = 0; i < SIZE; i++) {
        if (sudoku_puzzle[row][i] == num) {
            return false;
        }
    }

    // Check if num is in the given column
    for (int i = 0; i < SIZE; i++) {
        if (sudoku_puzzle[i][col] == num) {
            return false;
        }
    }

    // Check if num is in the given 3x3 grid
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (sudoku_puzzle[startRow + i][startCol + j] == num) {
                return false;
            }
        }
    }

    return true;
}

void print_sudoku() {
    for (int i = 0; i < SIZE; i++) {
        if (i % 3 == 0 && i != 0) {
            printf("---------------------\n");
        }
        for (int j = 0; j < SIZE; j++) {
            if (j % 3 == 0 && j != 0) {
                printf("| ");
            }
            if (sudoku_puzzle[i][j] == 0) {
                printf(". ");
            } else {
                printf("%d ", sudoku_puzzle[i][j]);
            }
        }
        printf("\n");
    }
}

bool solve() {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (sudoku_puzzle[row][col] == 0) {
                for (int num = 1; num <= SIZE; num++) {
                    if (possible(row, col, num)) {
                        sudoku_puzzle[row][col] = num;
                        if (solve()) {
                            return true;
                        }
                        sudoku_puzzle[row][col] = 0;
                    }
                }
                return false;
            }
        }
    }

    print_sudoku();
    printf("More possible solutions (press Enter to continue)");
    getchar();
    return true;
}

int main() {
    if (solve()) {
        printf("Sudoku solved successfully.\n");
    } else {
        printf("No solution exists.\n");
    }

    return 0;
}
