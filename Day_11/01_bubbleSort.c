// Bubble sort: compare neighbours and swap them if the left one is bigger.
// After every pass the biggest remaining value reaches its place at the end.
#include <stdio.h>

void printArray(int arr[], int n) {
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bubbleSort(int arr[], int n) {
    for(int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for(int j = 0; j < n - 1 - i; j++) {
            if(arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
            }
        }
        printf("After pass %d: ", i + 1);
        printArray(arr, n);
        if(swapped == 0) {             // no swap in a whole pass: already sorted, stop early
            break;
        }
    }
}

int main() {
    int arr[] = {5, 1, 4, 2, 8};
    int n = 5;

    printf("Before: ");
    printArray(arr, n);                // 5 1 4 2 8

    bubbleSort(arr, n);
    // After pass 1: 1 4 2 5 8
    // After pass 2: 1 2 4 5 8
    // After pass 3: 1 2 4 5 8   (no swap in this pass, so the loop stops)

    printf("Sorted: ");
    printArray(arr, n);                // 1 2 4 5 8

    return 0;
}
