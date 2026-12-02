// Linked list: reverse the list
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
    struct Node *t = head;
    while (t != NULL) {
        printf("%d -> ", t->data);
        t = t->next;
    }
    printf("NULL\n");
}

struct Node *reverse(struct Node *head) {
    struct Node* prev = NULL;
    struct Node* curr = head;
    struct Node* nextNode;

    while(curr != NULL) {
        nextNode = curr->next;      // 1. save the rest of the list
        curr->next = prev;          // 2. turn the arrow back
        prev = curr;                // 3. move prev forward
        curr = nextNode;            // 4. move curr forward
    }
    return prev;                    // prev is the new head
}

int main() {
    // linked list: 10 -> 20 -> 30 -> 40 -> 50 -> NULL
    struct Node *n1 = createNode(10);
    struct Node *n2 = createNode(20);
    struct Node *n3 = createNode(30);
    struct Node *n4 = createNode(40);
    struct Node *n5 = createNode(50);

    n1->next = n2;
    n2->next = n3;
    n3->next = n4;
    n4->next = n5;

    struct Node *head = n1;

    printf("Before: ");
    display(head);

    head = reverse(head);

    printf("After:  ");
    display(head);

    return 0;
}
