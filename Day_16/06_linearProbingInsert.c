// Linear probing (open addressing): every key lives inside the array.
// If the home cell (key % SIZE) is taken, try the next one: (home + 1) % SIZE, (home + 2) % SIZE ...
#include <stdio.h>

#define SIZE 10
#define EMPTY -1                       // this cell was never used

int table[SIZE];

void init() {
    for(int i = 0; i < SIZE; i++) {
        table[i] = EMPTY;
    }
}

void insert(int key) {
    int home = key % SIZE;
    for(int i = 0; i < SIZE; i++) {
        int index = (home + i) % SIZE;         // % SIZE wraps around from 9 to 0
        if(table[index] == EMPTY) {
            table[index] = key;
            printf("%d inserted at index %d (probes: %d)\n", key, index, i + 1);
            return;
        }
    }
    printf("Table is full\n");                 // every cell holds a key
}

void display() {
    for(int i = 0; i < SIZE; i++) {
        if(table[i] == EMPTY) {
            printf("[%d] -\n", i);
        } else {
            printf("[%d] %d\n", i, table[i]);
        }
    }
}

int main() {
    init();

    insert(23);                // 23 inserted at index 3 (probes: 1)
    insert(43);                // 43 inserted at index 4 (probes: 2)    tried 3, 4
    insert(13);                // 13 inserted at index 5 (probes: 3)    tried 3, 4, 5
    insert(24);                // 24 inserted at index 6 (probes: 3)    tried 4, 5, 6
    insert(9);                 // 9 inserted at index 9 (probes: 1)
    insert(19);                // 19 inserted at index 0 (probes: 2)    tried 9, 0 (wraps around)

    display();
    /*
    [0] 19
    [1] -
    [2] -
    [3] 23
    [4] 43
    [5] 13
    [6] 24
    [7] -
    [8] -
    [9] 9
    */
    return 0;
}
