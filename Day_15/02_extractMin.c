// Min heap extract: remove the root (the smallest value), move the last value
// to the root, then move it down (heapify) while it is bigger than a child
#include <stdio.h>

#define MAX 50

int heap[MAX] = {10, 15, 20, 30, 50, 40, 70, 60};   // already a min heap
int size = 8;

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

int extractMin() {
    int min = heap[0];
    heap[0] = heap[size - 1];          // the last value takes the root's place
    size--;
    heapify(heap, size, 0);
    return min;
}

void printArray(int arr[], int n) {
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    printf("Heap: ");
    printArray(heap, size);            // 10 15 20 30 50 40 70 60

    printf("%d removed\n", extractMin());          // 10 removed
    printf("Heap: ");
    printArray(heap, size);            // 15 30 20 60 50 40 70

    printf("%d removed\n", extractMin());          // 15 removed
    printf("Heap: ");
    printArray(heap, size);            // 20 30 40 60 50 70

    printf("%d removed\n", extractMin());          // 20 removed
    printf("Heap: ");
    printArray(heap, size);            // 30 50 40 60 70

    // the values come out smallest first: 10, 15, 20
    return 0;
}
