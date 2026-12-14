// Binary tree: height of the tree
#include <stdio.h>
#include <stdlib.h>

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

// Returns the height in edges: empty tree = -1, only one node = 0
int height(struct Node *root) {
    if(root == NULL) {
        return -1;
    }
    int leftHeight = height(root->left);
    int rightHeight = height(root->right);
    if(leftHeight > rightHeight) {
        return leftHeight + 1;
    }
    return rightHeight + 1;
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

    printf("Height: %d\n", height(root));        // 3

    return 0;
}
