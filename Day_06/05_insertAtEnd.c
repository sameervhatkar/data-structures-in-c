// Linked list: insert a node at the end
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *createNode(int value) {
    struct Node *n = malloc(sizeof(struct Node));
    if (n == NULL) {
        printf("Out of memory\n");
        exit(1);
    }
    n->data = value;
    n->next = NULL;
    return n;
}

void display(struct Node *head) {
    struct Node *t = head;
    while (t != NULL) {
        printf("%d -> ", t->data);
        t = t->next;
    }
    printf("NULL\n");
}

struct Node *insertAtEnd(struct Node *head, int value) {
    struct Node* nn = createNode(value);
    if(head == NULL) {
        return nn;
    }

    struct Node* temp = head;
    while(temp -> next != NULL) {
        temp = temp -> next;
    }

    temp -> next = nn;
    return head;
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

    head = insertAtEnd(head, 60);

    printf("After:  ");
    display(head);

    return 0;
}
