// Balance factor = height(left subtree) - height(right subtree); empty subtree height = -1
// AVL rule: every node has a balance factor of -1, 0 or +1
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

// height in edges: empty tree = -1, only one node = 0 (Day 13)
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

int balanceFactor(struct Node *root) {
    return height(root->left) - height(root->right);
}

// prints the balance factor of every node (preorder)
void printBalance(struct Node *root) {
    if(root == NULL) {
        return;
    }
    printf("%d: %d\n", root->data, balanceFactor(root));
    printBalance(root->left);
    printBalance(root->right);
}

// 1 if every node follows the AVL rule, else 0
int isAVL(struct Node *root) {
    if(root == NULL) {
        return 1;
    }
    int bf = balanceFactor(root);
    if(bf < -1 || bf > 1) {
        return 0;
    }
    return isAVL(root->left) && isAVL(root->right);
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

    printBalance(root);
    // 50: 1
    // 30: -1
    // 20: 0
    // 40: 1
    // 35: 0
    // 70: 0
    // 60: 0
    // 80: 0
    if(isAVL(root)) {
        printf("AVL tree\n");                      // AVL tree
    } else {
        printf("Not an AVL tree\n");
    }

    /*
        A BST that became a line:  10
                                     \
                                      20
                                        \
                                         30
    */
    struct Node *line = createNode(10);
    line->right = createNode(20);
    line->right->right = createNode(30);

    printBalance(line);
    // 10: -2
    // 20: -1
    // 30: 0
    if(isAVL(line)) {
        printf("AVL tree\n");
    } else {
        printf("Not an AVL tree\n");               // Not an AVL tree (10 has -2)
    }

    freeTree(root);
    freeTree(line);
    return 0;
}
