// Build a min heap from any array: call heapify on every non-leaf,
// from the last non-leaf (n / 2 - 1) back to the root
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

void printArray(int arr[], int n) {
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void buildHeap(int arr[], int n) {
    for(int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i);
        printf("After heapify(%d): ", i);
        printArray(arr, n);
    }
}

int main() {
    int arr[] = {20, 50, 30, 80, 10, 60, 40};
    int n = 7;

    printf("Before: ");
    printArray(arr, n);                // 20 50 30 80 10 60 40

    buildHeap(arr, n);
    // After heapify(2): 20 50 30 80 10 60 40   (30 is already smaller than 60 and 40)
    // After heapify(1): 20 10 30 80 50 60 40   (50 swaps with 10)
    // After heapify(0): 10 20 30 80 50 60 40   (20 swaps with 10, then stops)

    printf("Min heap: ");
    printArray(arr, n);                // 10 20 30 80 50 60 40

    return 0;
}
