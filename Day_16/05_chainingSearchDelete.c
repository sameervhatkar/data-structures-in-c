// Separate chaining: search and delete walk only the chain at the key's index
#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

struct Node {
    int data;
    struct Node *next;
};

struct Node *table[SIZE];

int hash(int key) {
    return key % SIZE;
}

void insert(int key) {
    int index = hash(key);
    struct Node *nn = malloc(sizeof(struct Node));
    if(nn == NULL) {
        printf("Out of memory\n");
        exit(1);
    }
    nn->data = key;
    nn->next = table[index];
    table[index] = nn;
}

// returns the node holding key, or NULL
struct Node *search(int key) {
    struct Node *temp = table[hash(key)];
    while(temp != NULL) {
        if(temp->data == key) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

// Day 6 delete by value: prev follows one node behind temp
void deleteKey(int key) {
    int index = hash(key);
    struct Node *temp = table[index];
    struct Node *prev = NULL;
    while(temp != NULL && temp->data != key) {
        prev = temp;
        temp = temp->next;
    }
    if(temp == NULL) {
        printf("%d not found\n", key);
        return;
    }
    if(prev == NULL) {                 // the key is the first node of the chain
        table[index] = temp->next;
    } else {
        prev->next = temp->next;
    }
    free(temp);
    printf("%d deleted\n", key);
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

void searchAndPrint(int key) {
    if(search(key) != NULL) {
        printf("%d found at index %d\n", key, hash(key));
    } else {
        printf("%d not found\n", key);
    }
}

int main() {
    int keys[6] = {23, 43, 13, 24, 9, 19};
    for(int i = 0; i < 6; i++) {
        insert(keys[i]);
    }
    // chain 3: 13 -> 43 -> 23,  chain 4: 24,  chain 9: 19 -> 9

    searchAndPrint(13);        // 13 found at index 3   (1 comparison: 13)
    searchAndPrint(33);        // 33 not found          (3 comparisons: 13, 43, 23)
    searchAndPrint(50);        // 50 not found          (0 comparisons: chain 0 is empty)

    deleteKey(43);             // 43 deleted            (13 now points to 23)
    deleteKey(50);             // 50 not found

    display();
    /*
    [0] NULL
    [1] NULL
    [2] NULL
    [3] 13 -> 23 -> NULL
    [4] 24 -> NULL
    [5] NULL
    [6] NULL
    [7] NULL
    [8] NULL
    [9] 19 -> 9 -> NULL
    */

    freeTable();
    return 0;
}
