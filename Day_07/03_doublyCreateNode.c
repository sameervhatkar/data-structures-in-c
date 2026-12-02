// Doubly linked list: create a node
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

int main() {
    struct DNode *head = NULL;

    head = createDNode(10);

    printf("Data: %d\n", head->data);
    if (head->prev == NULL)
        printf("Prev: NULL\n");
    if (head->next == NULL)
        printf("Next: NULL\n");

    return 0;
}
