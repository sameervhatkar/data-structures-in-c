// Selection sort: find the smallest value in the unsorted part
// and swap it to the front of that part.
#include <stdio.h>

void printArray(int arr[], int n) {
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void selectionSort(int arr[], int n) {
    for(int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for(int j = i + 1; j < n; j++) {
            if(arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        if(minIndex != i) {            // put the smallest at position i
            int temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
        }
        printf("After pass %d: ", i + 1);
        printArray(arr, n);
    }
}

int main() {
    int arr[] = {64, 25, 12, 22, 11};
    int n = 5;

    printf("Before: ");
    printArray(arr, n);                // 64 25 12 22 11

    selectionSort(arr, n);
    // After pass 1: 11 25 12 22 64
    // After pass 2: 11 12 25 22 64
    // After pass 3: 11 12 22 25 64
    // After pass 4: 11 12 22 25 64   (25 is already in place: no swap)

    printf("Sorted: ");
    printArray(arr, n);                // 11 12 22 25 64

    return 0;
}
