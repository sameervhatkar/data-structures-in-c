// BST: the smallest value is the leftmost node, the biggest is the rightmost node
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

struct Node *findMin(struct Node *root) {
    if(root == NULL) {
        return NULL;
    }
    while(root->left != NULL) {        // keep going left
        root = root->left;
    }
    return root;
}

struct Node *findMax(struct Node *root) {
    if(root == NULL) {
        return NULL;
    }
    while(root->right != NULL) {       // keep going right
        root = root->right;
    }
    return root;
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

    printf("Min: %d\n", findMin(root)->data);     // 20
    printf("Max: %d\n", findMax(root)->data);     // 80

    freeTree(root);
    return 0;
}
