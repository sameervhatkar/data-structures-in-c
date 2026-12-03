// Infix to postfix using a stack (operands are single letters or digits; operators + - * /)
#include <stdio.h>

#define MAX 100

char stack[MAX];
int top = -1;

int isEmpty() {
    return top == -1;
}

void push(char ch) {
    if (top == MAX - 1) {
        printf("Stack overflow\n");
        return;
    }
    top++;
    stack[top] = ch;
}

char pop() {
    if (isEmpty())
        return '\0';
    char ch = stack[top];
    top--;
    return ch;
}

char peek() {
    if (isEmpty())
        return '\0';
    return stack[top];
}

int precedence(char op) {
    if(op == '*' || op == '/')
        return 2;
    if(op == '+' || op == '-')
        return 1;
    return 0;                          // '(' : no operator may pop it
}

void infixToPostfix(char infix[], char postfix[]) {
    int k = 0;                         // next free place in postfix
    for(int i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];
        if(ch == '(')
            push(ch);
        else if(ch == ')') {
            while(peek() != '(')
                postfix[k++] = pop();
            pop();                     // remove the '(' itself
        }
        else if(ch == '+' || ch == '-' || ch == '*' || ch == '/') {
            while(isEmpty() == 0 && precedence(peek()) >= precedence(ch))
                postfix[k++] = pop();
            push(ch);
        }
        else if(ch != ' ')
            postfix[k++] = ch;         // an operand goes straight to the output
    }
    while(isEmpty() == 0)
        postfix[k++] = pop();
    postfix[k] = '\0';
}

// converts one expression and prints the result
void convert(char infix[]) {
    char postfix[MAX];
    top = -1;                          // start every conversion with an empty stack
    infixToPostfix(infix, postfix);
    printf("%-20s  ->  %s\n", infix, postfix);
}

int main() {
    char expr1[] = "a + b * c";
    char expr2[] = "(a + b) * c";
    char expr3[] = "a * b + c * d";
    char expr4[] = "(a + b) * (c - d)";
    char expr5[] = "a - b + c";
    char expr6[] = "a + b * c - d";

    convert(expr1);
    convert(expr2);
    convert(expr3);
    convert(expr4);
    convert(expr5);
    convert(expr6);

    return 0;
}
