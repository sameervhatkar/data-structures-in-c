#include<stdio.h>

void addMatrices(int rows, int cols, int a[][cols], int b[][cols], int sum[][cols]) {

    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            sum[i][j] = a[i][j] + b[i][j];
        }
    }

}

int main() {
    int rows, cols;
    printf("Please enter the number of rows and columns: ");
    scanf("%d %d", &rows, &cols);
    int arr[rows][cols];

    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            printf("Please enter the value of arr[%d][%d]: ", i, j);
            scanf("%d", &arr[i][j]);
        }
    }

    int brr[rows][cols];

    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            printf("Please enter the value of brr[%d][%d]: ", i, j);
            scanf("%d", &brr[i][j]);
        }
    }

    int crr[rows][cols];

    addMatrices(rows, cols, arr, brr, crr);

    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            printf("%d ", crr[i][j]);
        }
        printf("\n");
    }
}