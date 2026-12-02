// Circular linked list: print exactly one cycle
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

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

void display(struct Node *head) {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    struct Node *t = head;
    do {
        printf("%d -> ", t->data);
        t = t->next;
    } while (t != head);               // stop when we are back at head
    printf("(back to %d)\n", head->data);
}

int main() {
    // circular list: 10 -> 20 -> 30 -> 40 -> back to 10
    struct Node *n1 = createNode(10);
    struct Node *n2 = createNode(20);
    struct Node *n3 = createNode(30);
    struct Node *n4 = createNode(40);

    n1->next = n2;
    n2->next = n3;
    n3->next = n4;
    n4->next = n1;          // the last node points back to the first

    struct Node *head = n1;

    display(head);

    return 0;
}
