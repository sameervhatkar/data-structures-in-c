// Factorial using recursion: n! = n * (n-1)!, and 0! = 1! = 1
#include <stdio.h>

long long factorial(int n) {
    if(n <= 1)                         // base case: 0! = 1! = 1
        return 1;
    return n * factorial(n - 1);       // recursive case
}

int main() {
    printf("5! = %lld\n", factorial(5));
    printf("0! = %lld\n", factorial(0));
    printf("1! = %lld\n", factorial(1));
    printf("10! = %lld\n", factorial(10));
    printf("20! = %lld\n", factorial(20)); // long long holds up to 20!

    int n = -3;
    if(n < 0)
        printf("Factorial is not defined for negative numbers\n");
    else
        printf("%d! = %lld\n", n, factorial(n));

    return 0;
}
