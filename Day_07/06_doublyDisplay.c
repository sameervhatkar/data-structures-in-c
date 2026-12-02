// Doubly linked list: display forward and backward
#include <stdio.h>
#include <stdlib.h>

struct DNode {
    struct DNode *prev;
    int data;
    struct DNode *next;
};

struct DNode *createDNode(int value) {
    struct DNode *nn = malloc(sizeof(struct DNode));
    if (nn == NULL) {
        printf("Out of memory\n");
        exit(1);
    }
    nn->data = value;
    nn->prev = NULL;
    nn->next = NULL;
    return nn;
}

void displayForward(struct DNode *head) {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    struct DNode *t = head;
    while (t != NULL) {
        printf("%d ", t->data);
        t = t->next;
    }
    printf("\n");
}

void displayBackward(struct DNode *head) {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    struct DNode *t = head;
    while (t->next != NULL)            // first go to the last node
        t = t->next;
    while (t != NULL) {                // then walk back using prev
        printf("%d ", t->data);
        t = t->prev;
    }
    printf("\n");
}

int main() {
    // doubly linked list: 10 <-> 20 <-> 30
    struct DNode *n1 = createDNode(10);
    struct DNode *n2 = createDNode(20);
    struct DNode *n3 = createDNode(30);

    n1->next = n2;
    n2->prev = n1;
    n2->next = n3;
    n3->prev = n2;

    struct DNode *head = n1;

    printf("Forward:  ");
    displayForward(head);
    printf("Backward: ");
    displayBackward(head);

    return 0;
}
