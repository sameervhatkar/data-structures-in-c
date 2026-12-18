// Practical 20 (hashing part): the same keys go into two tables of size 10,
// one with chaining and one with linear probing, then the cost of finding each key is compared
#include <stdio.h>
#include <stdlib.h>

#define SIZE 10
#define EMPTY -1

struct Node {
    int data;
    struct Node *next;
};

struct Node *chain[SIZE];              // chaining: a linked list per cell
int probe[SIZE];                       // linear probing: the keys themselves

void insertChain(int key) {
    int index = key % SIZE;
    struct Node *nn = malloc(sizeof(struct Node));
    if(nn == NULL) {
        printf("Out of memory\n");
        exit(1);
    }
    nn->data = key;
    nn->next = chain[index];           // at the head of the chain
    chain[index] = nn;
}

void insertProbe(int key) {
    int home = key % SIZE;
    for(int i = 0; i < SIZE; i++) {
        int index = (home + i) % SIZE;
        if(probe[index] == EMPTY) {
            probe[index] = key;
            return;
        }
    }
}

// returns how many nodes were compared; *found becomes 1 if key is there
int searchChain(int key, int *found) {
    int comparisons = 0;
    struct Node *temp = chain[key % SIZE];
    *found = 0;
    while(temp != NULL) {
        comparisons++;
        if(temp->data == key) {
            *found = 1;
            break;
        }
        temp = temp->next;
    }
    return comparisons;
}

// returns how many cells were looked at (probes), the empty cell included
int searchProbe(int key, int *found) {
    int home = key % SIZE;
    *found = 0;
    for(int i = 0; i < SIZE; i++) {
        int index = (home + i) % SIZE;
        if(probe[index] == EMPTY) {
            return i + 1;
        }
        if(probe[index] == key) {
            *found = 1;
            return i + 1;
        }
    }
    return SIZE;
}

void display() {
    printf("Chaining:\n");
    for(int i = 0; i < SIZE; i++) {
        printf("[%d] ", i);
        struct Node *temp = chain[i];
        while(temp != NULL) {
            printf("%d -> ", temp->data);
            temp = temp->next;
        }
        printf("NULL\n");
    }
    printf("\nLinear probing:\n");
    for(int i = 0; i < SIZE; i++) {
        if(probe[i] == EMPTY) {
            printf("[%d] -\n", i);
        } else {
            printf("[%d] %d\n", i, probe[i]);
        }
    }
}

void freeChains() {
    for(int i = 0; i < SIZE; i++) {
        while(chain[i] != NULL) {
            struct Node *temp = chain[i];
            chain[i] = chain[i]->next;
            free(temp);
        }
    }
}

int main() {
    int keys[6] = {23, 43, 13, 24, 9, 19};
    int n = 6, found;

    for(int i = 0; i < SIZE; i++) {
        probe[i] = EMPTY;
    }
    for(int i = 0; i < n; i++) {
        insertChain(keys[i]);
        insertProbe(keys[i]);
    }
    display();
    // Chaining:        [3] 13 -> 43 -> 23 -> NULL   [4] 24 -> NULL   [9] 19 -> 9 -> NULL
    // Linear probing:  [0] 19   [3] 23   [4] 43   [5] 13   [6] 24   [9] 9

    int totalChain = 0, totalProbe = 0;
    printf("\nCost to find each key:\n");
    printf("Key   Chaining  Linear probing\n");
    for(int i = 0; i < n; i++) {
        int c = searchChain(keys[i], &found);
        int p = searchProbe(keys[i], &found);
        printf("%-5d %-9d %d\n", keys[i], c, p);
        totalChain = totalChain + c;
        totalProbe = totalProbe + p;
    }
    printf("Total %-9d %d\n", totalChain, totalProbe);
    /*
    Key   Chaining  Linear probing
    23    3         1
    43    2         2
    13    1         3
    24    1         3
    9     2         1
    19    1         2
    Total 10        12
    */

    printf("Load factor: %d / %d = %.2f\n", n, SIZE, (float)n / SIZE);     // Load factor: 6 / 10 = 0.60

    // a missing key: 33 (home 3)
    int c = searchChain(33, &found);
    printf("Search 33 with chaining: %s (comparisons: %d)\n", found ? "found" : "not found", c);
    int p = searchProbe(33, &found);
    printf("Search 33 with linear probing: %s (probes: %d)\n", found ? "found" : "not found", p);
    // Search 33 with chaining: not found (comparisons: 3)          13, 43, 23
    // Search 33 with linear probing: not found (probes: 5)         cells 3, 4, 5, 6, then 7 is EMPTY

    freeChains();
    return 0;
}
