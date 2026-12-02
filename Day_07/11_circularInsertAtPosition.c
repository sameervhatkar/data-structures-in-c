// Circular linked list: insert a node at a position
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

// position 1 = first node
struct Node *insertAtPosition(struct Node *head, int value, int pos) {
    if(pos < 1) {
        printf("Invalid position\n");
        return head;
    }
    if(pos == 1) {                      // same as insert at the beginning
        return insertAtBegin(head, value);
    }
    if(head == NULL) {                  // an empty list has only position 1
        printf("Invalid position\n");
        return head;
    }

    struct Node* temp = head;
    for(int i = 1; i < pos - 1; i++) {  // go to node (pos - 1)
        temp = temp->next;
        if(temp == head) {              // came back to head: the position is too big
            printf("Invalid position\n");
            return head;
        }
    }

    struct Node* nn = createNode(value);
    nn->next = temp->next;
    temp->next = nn;
    return head;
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
    int value, pos;

    printf("Before: ");
    display(head);

    printf("Enter value and position: ");
    scanf("%d %d", &value, &pos);

    head = insertAtPosition(head, value, pos);

    printf("After:  ");
    display(head);

    return 0;
}
