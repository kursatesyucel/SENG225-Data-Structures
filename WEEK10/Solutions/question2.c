/* SENG 225 - Question 2 (Medium): BST Insertion and Search */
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

/* Return the updated subtree root. / Guncellenen alt agac kokunu dondur. */
Node *insert(Node *root, int data) {
    if (root == NULL) return createNode(data);
    if (data < root->data)
        root->left = insert(root->left, data);
    else if (data > root->data)
        root->right = insert(root->right, data);
    /* Equal values are ignored. / Tekrar eden degerler eklenmez. */
    return root;
}

/* Left -> Root -> Right / Sol -> Kok -> Sag */
void inorder(Node *root) {
    if (root == NULL) return;
    inorder(root->left);
    printf(" %d", root->data);
    inorder(root->right);
}

/* Follow only the relevant subtree. / Yalnizca ilgili alt agaci ara. */
int search(Node *root, int target) {
    if (root == NULL) return 0;
    if (target == root->data) return 1;
    if (target < root->data) return search(root->left, target);
    return search(root->right, target);
}

int main(void) {
    int values[] = {50, 30, 70, 20, 40, 60, 80, 35, 40};
    int targets[] = {35, 80, 65};
    Node *root = NULL;

    for (size_t i = 0; i < sizeof values / sizeof values[0]; ++i)
        root = insert(root, values[i]);

    printf("Inorder:");
    inorder(root);
    putchar('\n');
    for (size_t i = 0; i < sizeof targets / sizeof targets[0]; ++i)
        printf("Search %d: %s\n", targets[i],
               search(root, targets[i]) ? "Found" : "Not found");

    /* Silent tests / Sessiz testler */
    assert(search(NULL, 50) == 0);
    assert(search(root, 50) == 1);
    assert(search(root, 35) == 1);
    assert(search(root, 80) == 1);
    assert(search(root, 65) == 0);
    assert(insert(root, 50) == root);
    freeTree(root);
    return EXIT_SUCCESS;
}
