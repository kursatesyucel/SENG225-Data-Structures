/* SENG 225 - Question 1 (Easy): Binary Tree and Traversal */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

/* Allocate and initialize a node. / Yeni dugumu olustur. */
Node *createNode(int data) {
    Node *node = malloc(sizeof *node);
    if (node == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

/* Free children before the parent. / Once cocuklari serbest birak. */
void freeTree(Node *root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

/* Root -> Left -> Right / Kok -> Sol -> Sag */
void preorder(Node *root) {
    if (root == NULL) return;
    printf(" %d", root->data);
    preorder(root->left);
    preorder(root->right);
}

/* Left -> Root -> Right / Sol -> Kok -> Sag */
void inorder(Node *root) {
    if (root == NULL) return;
    inorder(root->left);
    printf(" %d", root->data);
    inorder(root->right);
}

/* Left -> Right -> Root / Sol -> Sag -> Kok */
void postorder(Node *root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    printf(" %d", root->data);
}

int main(void) {
    Node *root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);
    root->left->right = createNode(5);
    root->right->right = createNode(6);

    printf("Preorder:");
    preorder(root);
    putchar('\n');
    printf("Inorder:");
    inorder(root);
    putchar('\n');
    printf("Postorder:");
    postorder(root);
    putchar('\n');

    /* Empty-tree checks / Bos agac testleri */
    preorder(NULL);
    inorder(NULL);
    postorder(NULL);
    freeTree(NULL);
    freeTree(root);
    return EXIT_SUCCESS;
}
