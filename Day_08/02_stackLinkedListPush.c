// Stack using a linked list: push
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *top = NULL;               // top is the first node; NULL means empty

struct Node *createNode(int value) {
    struct Node *nn = malloc(sizeof(struct Node));
    if (nn == NULL) {
        printf("Out of memory\n");
        exit(1);
    }
    nn->data = value;
    nn->next = NULL;
    return nn;
}

int isEmpty() {
    return top == NULL;
}

int isFull() {
    struct Node *temp = malloc(sizeof(struct Node));
    if (temp == NULL)
        return 1;                      // no memory left: the stack is full
    free(temp);
    return 0;
}

void push(int value) {
    if(isFull()) {
        printf("Stack Overflow\n");
        return;
    }

    struct Node* nn = createNode(value);
    nn->next = top;
    top = nn;
}

void display() {
    if (isEmpty()) {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack (top first): ");
    struct Node *t = top;
    while (t != NULL) {
        printf("%d ", t->data);
        t = t->next;
    }
    printf("\n");
}

int main() {
    push(10);
    push(20);
    push(30);
    display();

    return 0;
}
