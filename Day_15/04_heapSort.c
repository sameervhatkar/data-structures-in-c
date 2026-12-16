// Heap sort with a min heap: build a min heap, then again and again swap the root
// (the smallest value) with the last value of the heap part and heapify the root.
// The smallest values collect at the end, so the array ends in DESCENDING order.
// (With a max heap, the same code sorts in ascending order.)
#include <stdio.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// the value at index i moves down: swap with the SMALLER child until both children are bigger
void heapify(int arr[], int n, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    if(left < n && arr[left] < arr[smallest]) {
        smallest = left;
    }
    if(right < n && arr[right] < arr[smallest]) {
        smallest = right;
    }
    if(smallest != i) {
        swap(&arr[i], &arr[smallest]);
        heapify(arr, n, smallest);     // the value may still be bigger than its new children
    }
}

void buildHeap(int arr[], int n) {
    for(int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i);
    }
}

void printArray(int arr[], int n) {
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void heapSort(int arr[], int n) {
    buildHeap(arr, n);
    printf("Min heap: ");
    printArray(arr, n);
    for(int last = n - 1; last > 0; last--) {
        swap(&arr[0], &arr[last]);     // the smallest value goes to its final place
        heapify(arr, last, 0);         // fix the heap of the first 'last' values
        printf("Step %d:   ", n - last);
        printArray(arr, n);
    }
}

int main() {
    int arr[] = {20, 50, 30, 80, 10, 60, 40};
    int n = 7;

    heapSort(arr, n);
    // Min heap: 10 20 30 80 50 60 40
    // Step 1:   20 40 30 80 50 60 10
    // Step 2:   30 40 60 80 50 20 10
    // Step 3:   40 50 60 80 30 20 10
    // Step 4:   50 80 60 40 30 20 10
    // Step 5:   60 80 50 40 30 20 10
    // Step 6:   80 60 50 40 30 20 10

    printf("Sorted (descending): ");
    printArray(arr, n);                // 80 60 50 40 30 20 10

    return 0;
}
