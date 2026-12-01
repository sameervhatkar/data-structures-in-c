// Linked list: delete the node at a position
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

struct Node *deleteAtBeginning(struct Node *head) {
    if(head == NULL) {
        printf("List is empty\n");
        return head;
    }

    struct Node* temp = head;
    head = head -> next;
    free(temp);
    return head;
}

// position 1 = first node
struct Node *deleteAtPosition(struct Node *head, int pos) {
    if(head == NULL) {
        printf("List is empty\n");
        return head;
    }
    if(pos < 1) {
        printf("Invalid position\n");
        return head;
    }
    if(pos == 1) {
        return deleteAtBeginning(head);
    }

    struct Node* temp = head;
    for(int i = 1; i < pos - 1 && temp != NULL; i++) {    // go to node (pos - 1)
        temp = temp -> next;
    }
    if(temp == NULL || temp -> next == NULL) {
        printf("Invalid position\n");
        return head;
    }

    struct Node* del = temp -> next;
    temp -> next = del -> next;
    free(del);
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

    int pos;

    printf("Before: ");
    display(head);

    printf("Enter position to delete: ");
    scanf("%d", &pos);

    head = deleteAtPosition(head, pos);

    printf("After:  ");
    display(head);

    return 0;
}
