// Min heap insert (sift up): put the new value at the next free place,
// then move it up while it is smaller than its parent. Parent of i = (i - 1) / 2
#include <stdio.h>

#define MAX 50

int heap[MAX];
int size = 0;                          // number of values in the heap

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
    while(i > 0 && heap[i] < heap[(i - 1) / 2]) {
        swap(&heap[i], &heap[(i - 1) / 2]);
        i = (i - 1) / 2;               // continue from the parent's position
    }
}

void printArray(int arr[], int n) {
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    insert(10);
    insert(30);
    insert(20);
    insert(60);
    insert(50);
    insert(40);
    insert(70);
    printf("Heap: ");
    printArray(heap, size);            // 10 30 20 60 50 40 70

    insert(15);                        // 15 moves up past 60 and 30, stops below 10
    printf("After inserting 15: ");
    printArray(heap, size);            // 10 15 20 30 50 40 70 60

    insert(5);                         // 5 is the new smallest: it moves up to the root
    printf("After inserting 5: ");
    printArray(heap, size);            // 5 10 20 15 50 40 70 60 30

    printf("Min: %d\n", heap[0]);      // 5
    return 0;
}
