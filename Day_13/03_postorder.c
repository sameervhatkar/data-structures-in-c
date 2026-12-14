// Binary tree: postorder traversal (Left, Right, Root)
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

// Left, Right, Root
void postorder(struct Node *root) {
    if(root == NULL) {
        return;
    }
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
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

    printf("Postorder: ");
    postorder(root);       // 20 35 40 30 60 80 70 50
    printf("\n");

    return 0;
}
