// Stack using an array: isEmpty, isFull, push, pop, peek
#include <stdio.h>

#define MAX 5                          // the stack can hold at most 5 values

int stack[MAX];
int top = -1;                          // -1 means the stack is empty

int isEmpty() {
    if(top == -1)
        return 1;
    return 0;
}

int isFull() {
    if(top == MAX-1)
        return 1;
    return 0;
}

void push(int value) {
    if(isFull()) {
        printf("Stack Overflow\n");
        return;
    }
    top++;
    stack[top] = value;
}

int pop() {
    if(isEmpty()) {
        printf("Stack Underflow\n");
        return -1;
    }
    int key = stack[top];
    top--;
    return key;
}

int peek() {
    if(isEmpty()) {
        printf("Stack is empty\n");
        return -1;
    }
    int key = stack[top];
    return key;
}

int main() {
    push(10);
    push(20);
    push(30);
    printf("Top is %d\n", peek());

    printf("Popped %d\n", pop());
    printf("Top is %d\n", peek());

    push(40);
    push(50);
    push(60);
    push(70);                          // the stack is full now: overflow

    while (isEmpty() == 0)
        printf("Popped %d\n", pop());

    pop();                             // the stack is empty now: underflow

    return 0;
}
