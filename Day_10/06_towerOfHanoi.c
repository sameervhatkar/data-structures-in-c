// Tower of Hanoi: move n disks from A to C using B as the helper
#include <stdio.h>

int moves = 0;                         // counts the moves

void hanoi(int n, char from, char to, char helper) {
    if(n == 0)                         // base case: no disk to move
        return;
    hanoi(n - 1, from, helper, to);    // 1. move the top n-1 disks onto the helper rod
    moves++;
    printf("Move %d: disk %d from %c to %c\n", moves, n, from, to);   // 2. move the biggest disk
    hanoi(n - 1, helper, to, from);    // 3. move the n-1 disks onto the biggest disk
}

int main() {
    printf("3 disks:\n");
    hanoi(3, 'A', 'C', 'B');
    printf("Total moves: %d\n\n", moves);   // 2^3 - 1 = 7

    moves = 0;
    printf("2 disks:\n");
    hanoi(2, 'A', 'C', 'B');
    printf("Total moves: %d\n", moves);     // 2^2 - 1 = 3

    return 0;
}
