// Swap two numbers: call by value (does NOT work) vs call by pointer (works)
#include <stdio.h>

void swapByValue(int a, int b) {
    int t = a;
    a = b;
    b = t;
}

void swapByPointer(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

int main() {
    int x, y;
    printf("Enter two numbers: ");
    scanf("%d %d", &x, &y);

    swapByValue(x, y);
    printf("After call by value:   x = %d, y = %d\n", x, y);

    swapByPointer(&x, &y);
    printf("After call by pointer: x = %d, y = %d\n", x, y);

    return 0;
}