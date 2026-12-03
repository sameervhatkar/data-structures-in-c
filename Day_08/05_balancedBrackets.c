// Balanced brackets: check ( ) [ ] { } with a stack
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

int isMatchingPair(char open, char close) {
    if(open == '(' && close == ')') 
        return 1;
    if(open == '{' && close == '}') 
        return 1;
    if(open == '[' && close == ']') 
        return 1;

    return 0;
}

int isBalanced(char expr[]) {
    for(int i = 0; expr[i] != '\0'; i++) {
        char ch = expr[i];
        if(ch == '(' || ch == '[' || ch == '{')
            push(ch);
        else if(ch == ')' || ch == ']' || ch == '}') {     // only closing brackets are checked
            if(isEmpty())
                return 0;                  // a closing bracket with nothing open
            if(isMatchingPair(pop(), ch) == 0)
                return 0;                  // the wrong kind of bracket
        }
    }

    return isEmpty();
}

// checks one expression and prints the result
void check(char expr[]) {
    top = -1;                          // start every check with an empty stack
    if (isBalanced(expr))
        printf("%-20s  Balanced\n", expr);
    else
        printf("%-20s  Not balanced\n", expr);
}

int main() {
    char expr1[] = "(a + b) * [c - d]";
    char expr2[] = "{[()]}";
    char expr3[] = "(a + b]";
    char expr4[] = "((a + b)";
    char expr5[] = "a + b)";
    char expr6[] = "}{";

    check(expr1);
    check(expr2);
    check(expr3);
    check(expr4);
    check(expr5);
    check(expr6);

    return 0;
}
