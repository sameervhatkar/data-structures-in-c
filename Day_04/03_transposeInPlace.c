// Transpose a square matrix in place (no second matrix)
#include <stdio.h>

int main() {
    int n;
    printf("Enter size of the square matrix: ");
    scanf("%d", &n);

    int a[n][n];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            printf("Enter a[%d][%d]: ", i, j);
            scanf("%d", &a[i][j]);
        }

    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {   // only above the diagonal
            int t = a[i][j];
            a[i][j] = a[j][i];
            a[j][i] = t;
        }

    printf("Transpose:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%d ", a[i][j]);
        printf("\n");
    }

    return 0;
}