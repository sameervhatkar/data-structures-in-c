// Quick sort: partition puts a pivot (the last value) in its final place,
// smaller values to its left and the rest to its right; then sort each side.
#include <stdio.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void printArray(int arr[], int n) {
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// returns the pivot's final index
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;                   // end of the "smaller than pivot" part
    for(int j = low; j < high; j++) {
        if(arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);     // the pivot goes just after the smaller part
    return i + 1;
}

void quickSort(int arr[], int low, int high, int n) {
    if(low < high) {                   // 0 or 1 element: already sorted
        int p = partition(arr, low, high);
        printf("Pivot %d goes to index %d: ", arr[p], p);
        printArray(arr, n);
        quickSort(arr, low, p - 1, n);  // sort the values left of the pivot
        quickSort(arr, p + 1, high, n); // sort the values right of the pivot
    }
}

int main() {
    int arr[] = {10, 80, 30, 90, 40, 50, 70};
    int n = 7;

    printf("Before: ");
    printArray(arr, n);                // 10 80 30 90 40 50 70

    quickSort(arr, 0, n - 1, n);       // n is passed only to print the whole array
    // Pivot 70 goes to index 4: 10 30 40 50 70 90 80
    // Pivot 50 goes to index 3: 10 30 40 50 70 90 80
    // Pivot 40 goes to index 2: 10 30 40 50 70 90 80
    // Pivot 30 goes to index 1: 10 30 40 50 70 90 80
    // Pivot 80 goes to index 5: 10 30 40 50 70 80 90

    printf("Sorted: ");
    printArray(arr, n);                // 10 30 40 50 70 80 90

    return 0;
}
