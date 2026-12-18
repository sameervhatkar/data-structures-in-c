// The hash table idea: h(key) = key % 10 turns any key into an index from 0 to 9,
// so insert and search look at one cell only
#include <stdio.h>

#define SIZE 10
#define EMPTY -1                       // no key in this cell

int table[SIZE];

int hash(int key) {
    return key % SIZE;                 // with SIZE 10 the index is the last digit
}

void init() {
    for(int i = 0; i < SIZE; i++) {
        table[i] = EMPTY;
    }
}

void insert(int key) {
    int index = hash(key);
    if(table[index] != EMPTY) {
        printf("Collision: %d needs index %d, but %d is already there\n", key, index, table[index]);
        return;
    }
    table[index] = key;
    printf("%d stored at index %d\n", key, index);
}

// one step: look only at the key's own cell
void search(int key) {
    int index = hash(key);
    if(table[index] == key) {
        printf("%d found at index %d\n", key, index);
    } else {
        printf("%d not found\n", key);
    }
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

    insert(23);                // 23 stored at index 3
    insert(45);                // 45 stored at index 5
    insert(61);                // 61 stored at index 1
    insert(70);                // 70 stored at index 0
    insert(98);                // 98 stored at index 8

    display();
    /*
    [0] 70
    [1] 61
    [2] -
    [3] 23
    [4] -
    [5] 45
    [6] -
    [7] -
    [8] 98
    [9] -
    */

    search(45);                // 45 found at index 5
    search(50);                // 50 not found

    insert(53);                // Collision: 53 needs index 3, but 23 is already there
    return 0;
}
