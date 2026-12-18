// The division method: h(key) = key % m always gives an index from 0 to m - 1.
// A prime table size (m = 7) spreads keys with a pattern better than m = 10
#include <stdio.h>

void printIndexes(int keys[], int n) {
    printf("Key   key %% 10  key %% 7\n");
    for(int i = 0; i < n; i++) {
        printf("%-5d %-9d %d\n", keys[i], keys[i] % 10, keys[i] % 7);
    }
    printf("\n");
}

int main() {
    int keys[5] = {15, 22, 37, 41, 100};
    int tens[5] = {10, 20, 30, 40, 50};        // all five keys end in 0

    printIndexes(keys, 5);
    /*
    Key   key % 10  key % 7
    15    5         1
    22    2         1
    37    7         2
    41    1         6
    100   0         2
    */

    printIndexes(tens, 5);
    /*
    Key   key % 10  key % 7
    10    0         3
    20    0         6
    30    0         2
    40    0         5
    50    0         1
    */

    // m = 10: all five keys collide at index 0, nine cells stay empty
    // m = 7 (a prime): five different indexes, no collision
    return 0;
}
