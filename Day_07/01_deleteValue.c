// Linked list: delete a value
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

struct Node *deleteAtBeginning(struct Node *head) {
    if (head == NULL) {
        printf("List is empty\n");
        return head;
    }
    struct Node *t = head;
    head = head->next;
    free(t);
    return head;
}

struct Node *deleteValue(struct Node *head, int key) {
    if(head == NULL) {
        printf("List is empty\n");
        return head;
    }
    if(head->data == key) {             // the value is in the first node
        return deleteAtBeginning(head);
    }

    struct Node* temp = head;
    while(temp->next != NULL && temp->next->data != key) {    // stop just before the node
        temp = temp->next;
    }
    if(temp->next == NULL) {
        printf("%d not found\n", key);
        return head;
    }

    struct Node* del = temp->next;
    temp->next = del->next;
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

    int key;

    printf("Before: ");
    display(head);

    printf("Enter value to delete: ");
    scanf("%d", &key);

    head = deleteValue(head, key);

    printf("After:  ");
    display(head);

    return 0;
}
