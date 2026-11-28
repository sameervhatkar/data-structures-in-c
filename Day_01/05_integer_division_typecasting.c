// Integer division, remainder and type casting
#include <stdio.h>

int main() {
    int a, b;
    printf("Enter two integers (a b): ");
    scanf("%d %d", &a, &b);

    if (b == 0) {
        printf("Division by zero is not allowed\n");
        return 0;
    }

    double d = a / b;                 // int / int happens FIRST, then stored in double

    printf("a / b          = %d\n", a / b);
    printf("a %% b          = %d\n", a % b);
    printf("double d = a/b = %.2f\n", d);
    printf("(double)a / b  = %.2f\n", (double)a / b);

    return 0;
}