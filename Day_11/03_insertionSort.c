// Insertion sort: take the next value (key) and shift the bigger values
// of the sorted part one place right, then put the key in the gap.
#include <stdio.h>

void printArray(int arr[], int n) {
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void insertionSort(int arr[], int n) {
    for(int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while(j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];       // shift the bigger value one place right
            j--;
        }
        arr[j + 1] = key;
        printf("After inserting %d: ", key);
        printArray(arr, n);
    }
}

int main() {
    int arr[] = {12, 11, 13, 5, 6};
    int n = 5;

    printf("Before: ");
    printArray(arr, n);                // 12 11 13 5 6

    insertionSort(arr, n);
    // After inserting 11: 11 12 13 5 6
    // After inserting 13: 11 12 13 5 6
    // After inserting 5: 5 11 12 13 6
    // After inserting 6: 5 6 11 12 13

    printf("Sorted: ");
    printArray(arr, n);                // 5 6 11 12 13

    return 0;
}
