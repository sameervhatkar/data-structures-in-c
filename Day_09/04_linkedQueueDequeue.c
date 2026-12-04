// Queue using a linked list: dequeue
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *front = NULL;             // the first node: dequeue happens here
struct Node *rear = NULL;              // the last node: enqueue happens here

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

int isEmpty() {
    return front == NULL;
}

int isFull() {
    struct Node *temp = malloc(sizeof(struct Node));
    if (temp == NULL)
        return 1;                      // no memory left: the queue is full
    free(temp);
    return 0;
}

void enqueue(int value) {
    if (isFull()) {
        printf("Queue overflow\n");
        return;
    }
    struct Node *nn = createNode(value);
    if (rear == NULL) {                // empty queue: the node is both front and rear
        front = nn;
        rear = nn;
        return;
    }
    rear->next = nn;
    rear = nn;
}

int dequeue() {      
    if(front == NULL) {
        printf("Queue is Empty.\n");
        return -1;
    }

    struct Node* temp = front;
    int value = temp->data;
    front = front->next;
    if(front == NULL) {
        rear = NULL;
    }

    free(temp);
    return value;
}

void display() {
    if (isEmpty()) {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue (front to rear): ");
    struct Node *t = front;
    while (t != NULL) {
        printf("%d ", t->data);
        t = t->next;
    }
    printf("\n");
}

int main() {
    enqueue(10);
    enqueue(20);
    enqueue(30);
    display();

    printf("Dequeued %d\n", dequeue());
    display();

    printf("Dequeued %d\n", dequeue());
    printf("Dequeued %d\n", dequeue());
    display();

    dequeue();                         // the queue is empty now: underflow

    enqueue(40);                       // works only if rear was set back to NULL
    display();

    return 0;
}
