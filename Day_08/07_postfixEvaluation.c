// Postfix evaluation using a stack (single-digit numbers; operators + - * /)
#include <stdio.h>

#define MAX 100

int stack[MAX];
int top = -1;

void push(int value) {
    if (top == MAX - 1) {
        printf("Stack overflow\n");
        return;
    }
    top++;
    stack[top] = value;
}

int pop() {
    if (top == -1) {
        printf("Stack underflow\n");
        return 0;
    }
    int value = stack[top];
    top--;
    return value;
}

int evaluatePostfix(char expr[]) {
    for(int i = 0; expr[i] != '\0'; i++) {
        char ch = expr[i];
        if(ch >= '0' && ch <= '9')
            push(ch - '0');            // '7' - '0' gives the number 7
        else {
            int b = pop();             // the top is the SECOND number
            int a = pop();
            switch(ch) {
                case '+': push(a + b); break;
                case '-': push(a - b); break;
                case '*': push(a * b); break;
                case '/': push(a / b); break;
            }
        }
    }
    return pop();                      // the answer is the only value left
}

// evaluates one expression and prints the result
void evaluate(char expr[]) {
    top = -1;                          // start every evaluation with an empty stack
    printf("%-12s  =  %d\n", expr, evaluatePostfix(expr));
}

int main() {
    char expr1[] = "23*54*+9-";
    char expr2[] = "52-";
    char expr3[] = "93/";
    char expr4[] = "234*+";
    char expr5[] = "82/3*";

    evaluate(expr1);
    evaluate(expr2);
    evaluate(expr3);
    evaluate(expr4);
    evaluate(expr5);

    return 0;
}
