// Practical 23: priority queue using a min heap (hospital emergency room)
// Priority 1 is the most urgent (critical) and 5 the least urgent (low).
// Same priority: the patient who came first (smaller arrival number) is treated first.
#include <stdio.h>
#include <string.h>

#define MAX 20

struct Patient {
    char name[20];
    int priority;                      // 1 (critical) to 5 (low)
    int arrival;                       // 1, 2, 3 ... order of arrival
};

struct Patient heap[MAX];
int size = 0;
int arrivals = 0;

// 1 if patient a must be treated before patient b
int comesFirst(struct Patient a, struct Patient b) {
    if(a.priority != b.priority) {
        return a.priority < b.priority;
    }
    return a.arrival < b.arrival;
}

void swap(struct Patient *a, struct Patient *b) {
    struct Patient temp = *a;
    *a = *b;
    *b = temp;
}

void insert(char name[], int priority) {
    if(size == MAX) {
        printf("Waiting room is full\n");
        return;
    }
    int i = size;
    strcpy(heap[i].name, name);
    heap[i].priority = priority;
    arrivals++;
    heap[i].arrival = arrivals;
    size++;
    while(i > 0 && comesFirst(heap[i], heap[(i - 1) / 2])) {
        swap(&heap[i], &heap[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
    printf("%s added with priority %d\n", name, priority);
}

void heapify(int i) {
    int first = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    if(left < size && comesFirst(heap[left], heap[first])) {
        first = left;
    }
    if(right < size && comesFirst(heap[right], heap[first])) {
        first = right;
    }
    if(first != i) {
        swap(&heap[i], &heap[first]);
        heapify(first);
    }
}

struct Patient extract() {
    struct Patient next = heap[0];
    heap[0] = heap[size - 1];
    size--;
    heapify(0);
    return next;
}

// the array is a heap, not sorted: only index 0 is sure to be next
void display() {
    printf("Waiting (heap order, not treatment order):\n");
    for(int i = 0; i < size; i++) {
        printf("  [%d] %s  priority %d  arrival %d\n",
               i, heap[i].name, heap[i].priority, heap[i].arrival);
    }
}

int main() {
    insert("Ravi", 4);
    insert("Asha", 1);
    insert("Kiran", 3);
    insert("Meera", 1);
    insert("Arjun", 5);

    display();
    //   [0] Asha  priority 1  arrival 2
    //   [1] Meera  priority 1  arrival 4
    //   [2] Kiran  priority 3  arrival 3
    //   [3] Ravi  priority 4  arrival 1
    //   [4] Arjun  priority 5  arrival 5

    printf("Next: %s (priority %d)\n", heap[0].name, heap[0].priority);   // Next: Asha (priority 1)

    while(size > 0) {
        struct Patient p = extract();
        printf("Treating %s (priority %d)\n", p.name, p.priority);
    }
    // Treating Asha (priority 1)
    // Treating Meera (priority 1)    same priority as Asha, but Asha came first
    // Treating Kiran (priority 3)
    // Treating Ravi (priority 4)
    // Treating Arjun (priority 5)

    return 0;
}
