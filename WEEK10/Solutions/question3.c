/* SENG 225 - Question 3 (Hard): Recursive Tree Analysis */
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

/* Edge-based height. / Kenar sayisina gore yukseklik. */
int height(Node *root) {
    if (root == NULL) return -1;
    int left = height(root->left);
    int right = height(root->right);
    return 1 + (left > right ? left : right);
}

/* A leaf has no children. / Yaprak dugumun cocugu yoktur. */
int countLeaves(Node *root) {
    if (root == NULL) return 0;
    if (root->left == NULL && root->right == NULL) return 1;
    return countLeaves(root->left) + countLeaves(root->right);
}

/* Basic solution: check every subtree. / Temel cozum: her alt agaci kontrol et. */
int isBalanced(Node *root) {
    if (root == NULL) return 1;
    int left = height(root->left);
    int right = height(root->right);
    if (abs(left - right) > 1) return 0;
    return isBalanced(root->left) && isBalanced(root->right);
}

/* Bonus: O(n) postorder check. / Bonus: O(n) postorder denge kontrolu.
   -1: empty subtree / bos alt agac
   -2: unbalanced subtree / dengesiz alt agac
   >= 0: valid height / gecerli yukseklik */
static int balancedHeight(Node *root) {
    if (root == NULL) return -1;
    int left = balancedHeight(root->left);
    if (left == -2) return -2;
    int right = balancedHeight(root->right);
    if (right == -2) return -2;
    if (abs(left - right) > 1) return -2;
    return 1 + (left > right ? left : right);
}

int isBalancedOptimized(Node *root) {
    return balancedHeight(root) != -2;
}

static Node *buildTree(const int values[], size_t length) {
    Node *root = NULL;
    for (size_t i = 0; i < length; ++i)
        root = insert(root, values[i]);
    return root;
}

static void printAnalysis(const char *name, Node *root) {
    printf("%s:\n", name);
    printf("Height: %d\n", height(root));
    printf("Leaf count: %d\n", countLeaves(root));
    printf("Balanced: %s\n", isBalanced(root) ? "Yes" : "No");
}

static void testTree(Node *root, int expectedHeight, int expectedLeaves,
                     int expectedBalance) {
    assert(height(root) == expectedHeight);
    assert(countLeaves(root) == expectedLeaves);
    assert(isBalanced(root) == expectedBalance);
    assert(isBalancedOptimized(root) == expectedBalance);
}

int main(void) {
    int valuesA[] = {50, 30, 70, 20, 40, 60, 80, 35};
    int valuesB[] = {50, 30, 70, 20, 40, 80, 10, 90};
    Node *treeA = buildTree(valuesA, sizeof valuesA / sizeof valuesA[0]);
    Node *treeB = buildTree(valuesB, sizeof valuesB / sizeof valuesB[0]);

    printAnalysis("Tree A", treeA);
    putchar('\n');
    printAnalysis("Tree B", treeB);
    testTree(treeA, 3, 4, 1);
    testTree(treeB, 3, 3, 0);
    assert(height(treeB->left) == height(treeB->right));

    /* Additional tests from the notes / Ders notundaki ek testler */
    testTree(NULL, -1, 0, 1);
    Node *edge = insert(NULL, 10);
    testTree(edge, 0, 1, 1);
    edge = insert(edge, 20);
    testTree(edge, 1, 1, 1);
    edge = insert(edge, 30);
    edge = insert(edge, 40);
    testTree(edge, 3, 1, 0);

    freeTree(edge);
    freeTree(treeA);
    freeTree(treeB);
    return EXIT_SUCCESS;
}
