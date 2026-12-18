// Separate chaining: every cell of the table holds the head of a linked list (a chain).
// Keys with the same index share one chain; a new key goes at the head of its chain
#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

struct Node {
    int data;
    struct Node *next;
};

struct Node *table[SIZE];              // global: every chain starts as NULL

int hash(int key) {
    return key % SIZE;
}

// insert at the head of the chain (Day 6: insert at beginning)
void insert(int key) {
    int index = hash(key);
    struct Node *nn = malloc(sizeof(struct Node));
    if(nn == NULL) {
        printf("Out of memory\n");
        exit(1);
    }
    nn->data = key;
    nn->next = table[index];           // first: the new node points to the old head
    table[index] = nn;                 // then: the new node becomes the head
    printf("%d inserted at index %d\n", key, index);
}

void display() {
    for(int i = 0; i < SIZE; i++) {
        printf("[%d] ", i);
        struct Node *temp = table[i];
        while(temp != NULL) {
            printf("%d -> ", temp->data);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}

void freeTable() {
    for(int i = 0; i < SIZE; i++) {
        while(table[i] != NULL) {
            struct Node *temp = table[i];
            table[i] = table[i]->next;
            free(temp);
        }
    }
}

int main() {
    insert(23);                // 23 inserted at index 3
    insert(43);                // 43 inserted at index 3
    insert(13);                // 13 inserted at index 3
    insert(24);                // 24 inserted at index 4
    insert(9);                 // 9 inserted at index 9
    insert(19);                // 19 inserted at index 9

    display();
    /*
    [0] NULL
    [1] NULL
    [2] NULL
    [3] 13 -> 43 -> 23 -> NULL
    [4] 24 -> NULL
    [5] NULL
    [6] NULL
    [7] NULL
    [8] NULL
    [9] 19 -> 9 -> NULL
    */

    // 13 comes first in chain 3: it was inserted last, and new keys go at the head
    freeTable();
    return 0;
}
