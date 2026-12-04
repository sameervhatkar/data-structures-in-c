// Simple queue using an array: isEmpty, isFull, enqueue, dequeue, peek
#include <stdio.h>

#define MAX 5                          // the queue can hold at most 5 values

int queue[MAX];
int front = -1;                        // index of the first value; -1 means empty
int rear = -1;                         // index of the last value

int isEmpty() {
    return rear == -1 || front > rear;
}

int isFull() {
    return rear == MAX-1;
}

void enqueue(int value) {
    if(isFull()) {
        printf("Queue Overflow.\n");
        return;
    }

    if(front == -1)
        front = 0;
    rear++;
    queue[rear] = value;
}

int dequeue() {
    if(isEmpty()) {
        printf("Queue is underflow.\n");
        return -1;
    }

    int value = queue[front];
    front++;
    return value;
}

int peek() {
    if(isEmpty()) {
        printf("Queue is underflow.\n");
        return -1;
    }

    int value = queue[front];
    return value;
}

void display() {
    if (isEmpty()) {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue (front to rear): ");
    for (int i = front; i <= rear; i++)
        printf("%d ", queue[i]);
    printf("\n");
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
    display();
    printf("Front is %d\n", peek());

    enqueue(70);                       // index 0 and 1 are free, but rear == MAX - 1: overflow

    while (isEmpty() == 0)
        printf("Dequeued %d\n", dequeue());

    dequeue();                         // front > rear: the queue is empty now, underflow

    return 0;
}
