// Binary search tree: search for a value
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

// Returns the node that holds key, or NULL if key is not in the tree
struct Node *search(struct Node *root, int key) {
    if(root == NULL || root->data == key) {
        return root;
    }
    if(key < root->data) {
        return search(root->left, key);     // smaller: go left
    }
    return search(root->right, key);        // bigger: go right
}

void searchAndPrint(struct Node *root, int key) {
    if(search(root, key) != NULL)
        printf("%d found\n", key);
    else
        printf("%d not found\n", key);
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

    searchAndPrint(root, 60);   // 60 found
    searchAndPrint(root, 35);   // 35 found
    searchAndPrint(root, 45);   // 45 not found

    return 0;
}
