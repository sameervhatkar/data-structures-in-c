// Max heap: the same code as the min heap with every comparison flipped.
// Every parent is >= its children, so the BIGGEST value is at the root.
#include <stdio.h>

#define MAX 50

int heap[MAX];
int size = 0;

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void insert(int value) {
    if(size == MAX) {
        printf("Heap is full\n");
        return;
    }
    int i = size;
    heap[i] = value;
    size++;
    while(i > 0 && heap[i] > heap[(i - 1) / 2]) {      // > instead of <
        swap(&heap[i], &heap[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

// swap with the BIGGER child
void heapify(int arr[], int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    if(left < n && arr[left] > arr[largest]) {         // > instead of <
        largest = left;
    }
    if(right < n && arr[right] > arr[largest]) {
        largest = right;
    }
    if(largest != i) {
        swap(&arr[i], &arr[largest]);
        heapify(arr, n, largest);
    }
}

int extractMax() {
    int max = heap[0];
    heap[0] = heap[size - 1];
    size--;
    heapify(heap, size, 0);
    return max;
}

void printArray(int arr[], int n) {
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    insert(90);
    insert(80);
    insert(85);
    insert(70);
    insert(60);
    printf("Heap: ");
    printArray(heap, size);            // 90 80 85 70 60

    insert(95);                        // 95 is the new biggest: it moves up to the root
    printf("After inserting 95: ");
    printArray(heap, size);            // 95 80 90 70 60 85

    printf("%d removed\n", extractMax());          // 95 removed
    printf("Heap: ");
    printArray(heap, size);            // 90 80 85 70 60

    return 0;
}
