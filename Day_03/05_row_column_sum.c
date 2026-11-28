// Read a matrix and print the sum of each row and each column
#include <stdio.h>

int main() {
    int rows, cols;
    printf("Enter rows and columns: ");
    scanf("%d %d", &rows, &cols);

    int m[rows][cols];
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) {
            printf("Enter m[%d][%d]: ", i, j);
            scanf("%d", &m[i][j]);
        }

    for (int i = 0; i < rows; i++) {
        int sum = 0;
        for (int j = 0; j < cols; j++)
            sum += m[i][j];
        printf("Sum of row %d = %d\n", i, sum);
    }

    for (int j = 0; j < cols; j++) {
        int sum = 0;
        for (int i = 0; i < rows; i++)
            sum += m[i][j];
        printf("Sum of column %d = %d\n", j, sum);
    }

    return 0;
}