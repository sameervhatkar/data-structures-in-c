// BST delete: case 1 (leaf), case 2 (one child), case 3 (two children)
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
    while(root->left != NULL) {
        root = root->left;
    }
    return root;
}

// deletes key (if it is in the tree) and returns the new root
struct Node *deleteNode(struct Node *root, int key) {
    if(root == NULL) {
        return NULL;                               // key is not in the tree
    }
    if(key < root->data) {
        root->left = deleteNode(root->left, key);
    } else if(key > root->data) {
        root->right = deleteNode(root->right, key);
    } else {
        // found the node to delete
        if(root->left == NULL) {                   // case 1 (leaf) or case 2 (only a right child)
            struct Node *temp = root->right;
            free(root);
            return temp;
        }
        if(root->right == NULL) {                  // case 2 (only a left child)
            struct Node *temp = root->left;
            free(root);
            return temp;
        }
        struct Node *succ = findMin(root->right);  // case 3: two children
        root->data = succ->data;                   // copy the inorder successor
        root->right = deleteNode(root->right, succ->data);
    }
    return root;
}

void inorder(struct Node *root) {
    if(root == NULL) {
        return;
    }
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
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

void show(struct Node *root) {
    printf("Inorder: ");
    inorder(root);
    printf("  (root is %d)\n", root->data);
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

    show(root);                    // Inorder: 20 30 35 40 50 60 70 80  (root is 50)

    root = deleteNode(root, 20);   // case 1: 20 is a leaf
    show(root);                    // Inorder: 30 35 40 50 60 70 80  (root is 50)

    root = deleteNode(root, 30);   // case 2: 30 now has one child (40)
    show(root);                    // Inorder: 35 40 50 60 70 80  (root is 50)

    root = deleteNode(root, 50);   // case 3: two children, 60 (inorder successor) takes its place
    show(root);                    // Inorder: 35 40 60 70 80  (root is 60)

    freeTree(root);
    return 0;
}
