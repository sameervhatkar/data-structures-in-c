// Menu-driven calculator: one function per operation, switch inside do-while


#include <stdio.h>

double add(double a, double b) {
    return a + b;
}

double subtract(double a, double b) {
    return a - b;
}

double multiply(double a, double b) {
    return a * b;
}

double divide(double a, double b) {
    return a / b;
}

int modulus(int a, int b) {
    return a % b;
}

double power(double base, int exp) {
    double result = 1;
    for (int i = 1; i <= exp; i++)
        result = result * base;
    return result;
}

int main() {
    int choice;
    double x, y;
    int m, n;

    do {
        printf("\n===== CALCULATOR =====\n");
        printf("1. Add\n2. Subtract\n3. Multiply\n");
        printf("4. Divide\n5. Modulus\n6. Power\n0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &x, &y);
            printf("Result: %.2f + %.2f = %.2f\n", x, y, add(x, y));
            break;

        case 2:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &x, &y);
            printf("Result: %.2f - %.2f = %.2f\n", x, y, subtract(x, y));
            break;

        case 3:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &x, &y);
            printf("Result: %.2f * %.2f = %.2f\n", x, y, multiply(x, y));
            break;

        case 4:
            printf("Enter dividend and divisor: ");
            scanf("%lf %lf", &x, &y);
            if (y == 0)
                printf("Error: division by zero is not allowed.\n");
            else
                printf("Result: %.2f / %.2f = %.2f\n", x, y, divide(x, y));
            break;

        case 5:
            printf("Enter two integers: ");
            scanf("%d %d", &m, &n);
            if (n == 0)
                printf("Error: modulus by zero is not allowed.\n");
            else
                printf("Result: %d %% %d = %d\n", m, n, modulus(m, n));
            break;

        case 6:
            printf("Enter base and exponent: ");
            scanf("%lf %d", &x, &n);
            if (n < 0)
                printf("Error: exponent must be 0 or more.\n");
            else
                printf("Result: %.2f ^ %d = %.2f\n", x, n, power(x, n));
            break;

        case 0:
            printf("Thank you. Exiting calculator.\n");
            break;

        default:
            printf("Invalid choice. Please choose 0-6.\n");
        }
    } while (choice != 0);

    return 0;
}