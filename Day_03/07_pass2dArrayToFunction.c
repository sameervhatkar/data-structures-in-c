// Passing a 2D array to a function: the column count must be given
#include <stdio.h>

#define COLS 3

void printMatrix(int rows, int m[][COLS]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < COLS; j++)
            printf("%d ", m[i][j]);
        printf("\n");
    }
}

int total(int rows, int m[][COLS]) {
    int sum = 0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < COLS; j++)
            sum += m[i][j];
    return sum;
}

int main() {
    int grid[2][COLS] = {{1, 2, 3}, {4, 5, 6}};

    printMatrix(2, grid);
    printf("Total = %d\n", total(2, grid));

    return 0;
}