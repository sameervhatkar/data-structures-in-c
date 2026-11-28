// Passing a 1D array to a function (the size is passed separately)
#include <stdio.h>

int sumArray(int arr[], int n) {
    int sum = 0;
    for (int i = 0; i < n; i++)
        sum += arr[i];
    return sum;
}

void doubleElements(int arr[], int n) {     // changes the caller's array
    for (int i = 0; i < n; i++)
        arr[i] = arr[i] * 2;
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int n;
    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n];
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    printf("Sum = %d\n", sumArray(arr, n));

    doubleElements(arr, n);
    printf("After doubleElements: ");
    printArray(arr, n);

    return 0;
}