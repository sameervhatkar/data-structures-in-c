// Level order traversal: level by level, left to right, using a queue of node pointers
#include <stdio.h>
#include <stdlib.h>

#define MAX 100                        // the queue can hold at most 100 node pointers

struct Node {
    int data;
    struct Node *left;
    struct Node *right;
};

struct Node *createNode(int value) {
    struct Node *nn = malloc(sizeof(struct Node));
    if(nn == NULL) {
        printf("Out of memory\n");
        exit(1);
    }
    nn->data = value;
    nn->left = NULL;
    nn->right = NULL;
    return nn;
}

void levelOrder(struct Node *root) {
    struct Node *queue[MAX];
    int front = 0, rear = 0;                   // the queue is empty when front == rear
    if(root == NULL) {
        return;
    }
    queue[rear++] = root;                      // enqueue the root
    while(front < rear) {
        struct Node *curr = queue[front++];    // dequeue
        printf("%d ", curr->data);
        if(curr->left != NULL) {
            queue[rear++] = curr->left;        // enqueue the left child
        }
        if(curr->right != NULL) {
            queue[rear++] = curr->right;       // enqueue the right child
        }
    }
}

// frees every node: children first, then the node itself
void freeTree(struct Node *root) {
    if(root == NULL) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    /*
                  50
                /    \
              30      70
             /  \    /  \
           20   40  60   80
                /
              35
    */

    struct Node *root = createNode(50);
    root->left = createNode(30);
    root->right = createNode(70);
    root->left->left = createNode(20);
    root->left->right = createNode(40);
    root->left->right->left = createNode(35);
    root->right->left = createNode(60);
    root->right->right = createNode(80);

    printf("Level order: ");
    levelOrder(root);          // 50 30 70 20 40 60 80 35
    printf("\n");

    freeTree(root);
    return 0;
}
