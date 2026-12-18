// Linear probing: search follows the same path as insert and stops at an EMPTY cell.
// Delete marks the cell DELETED (not EMPTY), so the keys after it can still be found
#include <stdio.h>

#define SIZE 10
#define EMPTY -1                       // this cell was never used: a search stops here
#define DELETED -2                     // a key was here: a search must go on past it

int table[SIZE];

void init() {
    for(int i = 0; i < SIZE; i++) {
        table[i] = EMPTY;
    }
}

// returns the index of key, or -1 if it is not in the table
int search(int key) {
    int home = key % SIZE;
    for(int i = 0; i < SIZE; i++) {
        int index = (home + i) % SIZE;
        if(table[index] == EMPTY) {
            return -1;                 // insert would have used this cell: key is not further on
        }
        if(table[index] == key) {
            return index;
        }
    }
    return -1;                         // every cell was checked
}

// the key goes into the first EMPTY or DELETED cell from its home index
void insert(int key) {
    int home = key % SIZE;
    for(int i = 0; i < SIZE; i++) {
        int index = (home + i) % SIZE;
        if(table[index] == EMPTY || table[index] == DELETED) {
            table[index] = key;
            printf("%d inserted at index %d\n", key, index);
            return;
        }
    }
    printf("Table is full\n");
}

void deleteKey(int key) {
    int index = search(key);
    if(index == -1) {
        printf("%d not found\n", key);
        return;
    }
    table[index] = DELETED;
    printf("%d deleted from index %d\n", key, index);
}

void searchAndPrint(int key) {
    int index = search(key);
    if(index != -1) {
        printf("%d found at index %d\n", key, index);
    } else {
        printf("%d not found\n", key);
    }
}

void display() {
    for(int i = 0; i < SIZE; i++) {
        if(table[i] == EMPTY) {
            printf("[%d] -\n", i);
        } else if(table[i] == DELETED) {
            printf("[%d] DELETED\n", i);
        } else {
            printf("[%d] %d\n", i, table[i]);
        }
    }
}

int main() {
    int keys[6] = {23, 43, 13, 24, 9, 19};
    init();
    for(int i = 0; i < 6; i++) {
        insert(keys[i]);
    }
    // indexes 3, 4, 5, 6, 9, 0   ->   table: 19 - - 23 43 13 24 - - 9

    searchAndPrint(13);        // 13 found at index 5   (cells 3, 4, 5)
    searchAndPrint(33);        // 33 not found          (cells 3, 4, 5, 6, then 7 is EMPTY)
    searchAndPrint(19);        // 19 found at index 0   (cells 9, 0)

    deleteKey(43);             // 43 deleted from index 4
    searchAndPrint(13);        // 13 found at index 5   (cell 4 is DELETED, so the search goes on)
                               // if cell 4 were EMPTY, the search would stop there: "13 not found"

    insert(53);                // 53 inserted at index 4   (insert reuses the DELETED cell)

    display();
    /*
    [0] 19
    [1] -
    [2] -
    [3] 23
    [4] 53
    [5] 13
    [6] 24
    [7] -
    [8] -
    [9] 9
    */
    return 0;
}
