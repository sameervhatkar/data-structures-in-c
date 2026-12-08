// Fibonacci: recursion vs a loop, and how many calls the recursion makes
#include <stdio.h>

int calls = 0;                         // counts how many times fib() is called

int fib(int n) {
    calls++;
    if(n <= 1)                         // base cases: fib(0) = 0, fib(1) = 1
        return n;
    return fib(n - 1) + fib(n - 2);    // two recursive calls
}

int fibLoop(int n) {
    if(n <= 1)
        return n;
    int a = 0, b = 1, c;
    for(int i = 2; i <= n; i++) {      // the next number = sum of the last two
        c = a + b;
        a = b;
        b = c;
    }
    return b;
}

void compare(int n) {
    calls = 0;
    int result = fib(n);
    printf("fib(%d) = %d  (recursion: %d calls, loop: %d)\n", n, result, calls, fibLoop(n));
}

int main() {
    printf("First 10 Fibonacci numbers: ");
    for(int i = 0; i < 10; i++)
        printf("%d ", fibLoop(i));
    printf("\n");

    compare(5);                        // 15 calls
    compare(10);                       // 177 calls
    compare(20);                       // 21891 calls
    compare(30);                       // 2692537 calls: the same values again and again

    return 0;
}
