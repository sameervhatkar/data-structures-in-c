// Circular linked list: insert a node at the end and at the beginning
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

struct Node *insertAtEnd(struct Node *head, int value) {
    struct Node* nn = createNode(value);

    if(head == NULL) {
        nn->next = nn;
        return nn;
    }

    struct Node* temp = head;
    while(temp->next != head) {
        temp = temp->next;
    }
    temp->next = nn;
    nn->next = head;
    return head;
}

struct Node *insertAtBegin(struct Node *head, int value) {
    struct Node* nn = createNode(value);

    if(head == NULL) {                  // empty list: the node points to itself
        nn->next = nn;
        return nn;
    }

    nn->next = head;
    struct Node* temp = head;
    while(temp->next != head) {
        temp = temp->next;
    }
    temp->next = nn;
    head = nn;
    return head;
}

int main() {
    struct Node *head = NULL;

    head = insertAtEnd(head, 10);
    display(head);

    head = insertAtEnd(head, 20);
    head = insertAtEnd(head, 30);
    head = insertAtEnd(head, 40);
    head = insertAtBegin(head, 5);
    display(head);

    return 0;
}
