#include<stdio.h>

void transpose(int rows, int cols, int arr[][cols], int t[][rows]) {
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            t[j][i] = arr[i][j];
        }
    }
}

int main() {
    int rows, cols;

    printf("Please enter number of rows and cols: ");
    scanf("%d %d", &rows, &cols);

    int arr[rows][cols];

    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            printf("Please enter the value of arr[%d][%d]: ", i, j);
            scanf("%d", &arr[i][j]);
        }
    }
    int t[cols][rows];
    transpose(rows, cols, arr, t);

    for(int i = 0; i < cols; i++) {
        for(int j = 0; j < rows; j++) {
            printf("%d ", t[i][j]);
        }
        printf("\n");
    }
}