// Linked list: create a node
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *createNode(int value) {
    struct Node* nn;
    nn = (struct Node* )malloc(sizeof(struct Node));

    if(nn == NULL) {
        printf("Sorry, not able to create a node.\n");
        exit(1);
    }
    nn->data = value;
    nn->next = NULL;

    return nn;
}

int main() {
    struct Node *nn;
    nn = createNode(10);

    printf("%d\n", nn->data);

    return 0;
}
