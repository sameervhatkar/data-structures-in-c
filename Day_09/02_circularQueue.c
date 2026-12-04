// Circular queue using an array: isEmpty, isFull, enqueue, dequeue, display
#include <stdio.h>

#define MAX 5                          // the queue can hold at most 5 values

int queue[MAX];
int front = -1;                        // index of the first value; -1 means empty
int rear = -1;                         // index of the last value

int isEmpty() {
    return front == -1;
}

int isFull() {
    return front == (rear + 1) % MAX;
}

void enqueue(int value) {
    if(isFull()) {
        printf("Queue Overflow.\n");
        return;
    }

    if(front == -1)
        front =0;
    rear = (rear + 1) % MAX;
    queue[rear] = value;
    return;
}

int dequeue() {
    if(isEmpty()) {
        printf("Queue underflow.\n");
        return -1;
    }
    int value = queue[front];
    if(front == rear) {
        front = -1;
        rear = -1;
    }
    else
        front = (front + 1) % MAX;
    return value;
}

void display() {
    if(isEmpty()) {
        printf("Queue is empty.\n");
        return;
    }

    int i = front;
    while(i != rear) {
        printf("%d ", queue[i]);
        i = (i+1) % MAX;
    }
    printf("%d\n", queue[rear]);
}

int main() {
    enqueue(10);
    enqueue(20);
    enqueue(30);
    enqueue(40);
    enqueue(50);
    display();

    enqueue(60);                       // the queue is full now: overflow

    printf("Dequeued %d\n", dequeue());
    printf("Dequeued %d\n", dequeue());

    enqueue(60);                       // rear wraps around to index 0
    enqueue(70);                       // index 1
    display();

    enqueue(80);                       // full again: overflow

    while (isEmpty() == 0)
        printf("Dequeued %d\n", dequeue());

    dequeue();                         // the queue is empty now: underflow
    display();

    return 0;
}
