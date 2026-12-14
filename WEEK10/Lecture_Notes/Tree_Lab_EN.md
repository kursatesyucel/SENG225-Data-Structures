# SENG 225 – Data Structures Lab: Trees

**Topic:** Binary Tree, Binary Search Tree (BST), Tree Traversal and Recursive Tree Analysis  
**Programming language:** C  
**Suggested duration:** 90 minutes  
**Prerequisites:** `struct`, pointers, `malloc`, functions and recursion

## Learning outcomes

- Explain the fundamental concepts of tree data structures.
- Construct a binary tree using pointers and structures.
- Implement preorder, inorder and postorder traversal algorithms.
- Perform insertion and search operations on a Binary Search Tree.
- Calculate tree height and leaf count, and determine whether a tree is height-balanced using recursion.

| Section | Difficulty | Instruction | Practice |
|---|---|---:|---:|
| 1 | Easy | 10 min | 15 min |
| 2 | Medium | 10 min | 20 min |
| 3 | Hard | 10 min | 25 min |
| **Total** | | **30 min** | **60 min** |

---

# Section 1 – Binary Tree and Tree Traversal

## 1.1. What is a tree?

A tree is a non-linear data structure that organizes data hierarchically. Unlike linear data structures such as arrays and linked lists, a node in a tree may be connected to multiple child nodes.

```text
            10
           /  \
          5    20
         / \     \
        3   7     30
```

| Term | Definition | Example |
|---|---|---|
| Node | An individual element of a tree | 10, 5, 20 ... |
| Root | The topmost node of a tree | 10 |
| Edge | A connection between two nodes | 10 → 5 |
| Parent | The node directly above a given node | 5 is the parent of 3 |
| Child | A direct descendant of a node | 5 and 20 are children of 10 |
| Leaf | A node with no children | 3, 7, 30 |
| Subtree | A node together with all its descendants | 5, 3, 7 |
| Depth | Number of edges from the root to a node | Depth of 7 is 2 |
| Height | Number of edges from a node to its farthest descendant leaf | Height of the tree is 2 |

A binary tree is a tree in which every node has **at most two children**. Being a binary tree does not imply that its values are ordered.

## 1.2. Representing a tree node in C

Instead of the single `next` pointer used in a singly linked list, each binary tree node has two pointers: `left` and `right`.

The following code is the common starting point for all three questions:

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

Node *createNode(int data) {
    Node *newNode = malloc(sizeof *newNode);
    if (newNode == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}
```

For example, to create a binary tree with three nodes:

```c
Node *root = createNode(10);
root->left = createNode(5);
root->right = createNode(20);
```

When a child does not exist, its corresponding pointer is `NULL`. If `root == NULL`, the tree is empty.

## 1.3. Tree traversal

Traversal is the process of visiting every node in a tree in a particular order. There are three fundamental depth-first traversal methods:

| Method | Visiting order | Output for the six-node example above |
|---|---|---|
| Preorder | Root → Left → Right | `10 5 3 7 20 30` |
| Inorder | Left → Root → Right | `3 5 7 10 20 30` |
| Postorder | Left → Right → Root | `3 7 5 30 20 10` |

With recursion, each subtree is traversed according to the same rule. The function must stop when it encounters an empty subtree.

Example: implementing preorder traversal only.

```c
void preorder(Node *root) {
    if (root == NULL)
        return;

    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}
```

For inorder and postorder, the same three operations are performed in a different order. Every traversal visits each node once: time complexity is `O(n)` and auxiliary recursive stack space is `O(h + 1)` for a nonempty tree, with constant space for an empty tree. Here, `n` is the number of nodes and `h` is the edge-based height.

> Quick classroom question: How does the visiting order change if the `printf` statement is placed between the two recursive calls?

## Question 1 – Build and Traverse a Binary Tree (Easy)

Manually construct the following binary tree using the `createNode()` function.

```text
              1
            /   \
           2     3
          / \     \
         4   5     6
```

### Requirements

1. Dynamically allocate all six nodes and establish their pointer connections.
2. Implement the following three traversal functions. You may reuse the preorder example from the lecture notes.
3. Call the functions in `main()` and print each traversal order.
4. Verify that the functions safely handle an empty tree (`NULL`).

```c
void preorder(Node *root);
void inorder(Node *root);
void postorder(Node *root);
```

### Expected output

```text
Preorder: 1 2 4 5 3 6
Inorder: 4 2 5 1 3 6
Postorder: 4 5 2 6 3 1
```

**Constraint:** Traversals must be implemented recursively. Directly printing the expected sequence does not constitute a solution.

**Review question:** Is this tree a Binary Search Tree? Why or why not?

---

# Section 2 – Binary Search Tree (BST)

## 2.1. What is a BST?

A Binary Search Tree is a special type of binary tree that satisfies the following ordering rules at every node:

- All values in the left subtree are smaller than the node's value.
- All values in the right subtree are greater than the node's value.
- Every subtree must satisfy the same rules.

In this lab, duplicate values are not inserted into the tree.

```text
              40
            /    \
          20      60
         /  \    /  \
        10  30  50  70
```

An inorder traversal of a BST produces values in ascending order. However, comparing a node only with its immediate children is not sufficient to establish the BST property; the rule applies to entire subtrees.

## 2.2. Insertion

To insert 25 into the example BST:

```text
25 < 40  → go left
25 > 20  → go right
25 < 30  → go left
NULL     → create a new node
```

Pseudocode for recursive insertion:

```text
INSERT(root, value):
    If root is empty, return a new node.
    If value < root.data:
        root.left = INSERT(root.left, value)
    If value > root.data:
        root.right = INSERT(root.right, value)
    Return root.
```

The address of a newly created node is returned to the previous recursive call so the appropriate pointer can be updated. Therefore, the returned pointer must also be assigned when inserting into an initially empty tree:

```c
Node *root = NULL;
root = insert(root, 40);
root = insert(root, 20);
```

## 2.3. Search

The ordering property of a BST allows a search algorithm to compare the target with the current node and proceed into only one subtree.

For example, searching for 50 follows the path `40 → 60 → 50`. If the search reaches `NULL`, the target is not present.

| Operation | Balanced BST | Worst case (skewed BST) |
|---|---|---|
| Insertion | `O(log n)` | `O(n)` |
| Search | `O(log n)` | `O(n)` |
| Inorder traversal | `O(n)` | `O(n)` |

A standard BST does not automatically balance itself. For example, inserting sorted values can produce the following structure:

```text
10
  \
   20
     \
      30
        \
         40
```

> Quick classroom question: How many nodes must be visited to find 40 in this tree? Is the number of remaining elements necessarily halved at each step, as in binary search on a sorted array?

## Question 2 – BST Insertion and Search (Medium)

Create an empty BST and insert the following values **in the given order**:

```c
int values[] = {50, 30, 70, 20, 40, 60, 80, 35, 40};
```

### Requirements

1. Implement `insert()` recursively. Do not insert duplicate values.
2. Use a loop to insert all array elements into the tree. Initially, `root` must be `NULL`.
3. Reuse your `inorder()` function from Question 1 to print the tree values in ascending order.
4. Implement `search()` recursively. Return `1` if the target exists and `0` otherwise.
5. Search for `35`, `80` and `65`, in that order, and print the results.

```c
Node *insert(Node *root, int data);
int search(Node *root, int target);
```

### Expected output

```text
Inorder: 20 30 35 40 50 60 70 80
Search 35: Found
Search 80: Found
Search 65: Not found
```

**Additional test:** Calling `search(NULL, 50)` on an empty tree must return `0`.

**Review question:** What would the worst-case search complexity be if the given elements were inserted in ascending order?

---

# Section 3 – Recursive Tree Analysis

## 3.1. Height and leaf count

The height of a tree is the number of edges on the longest path from the root to a leaf. This lab uses the following definitions:

```text
Empty tree:       height = -1
Single-node tree: height = 0
```

Example:

```text
             8               height = 2 (node 8)
           /   \
          4     12           height = 1 (node 4)
         / \
        2   6                height = 0 (leaves 2, 6 and 12)
```

The height of a node is calculated by adding 1 to the greater of its two subtree heights:

```text
height(node) = 1 + max(height(node.left), height(node.right))
height(NULL) = -1
```

A leaf is a node whose `left` and `right` pointers are both `NULL`. The example tree has three leaves: 2, 6 and 12.

When calculating tree properties recursively, consider three cases:

1. Empty tree: What is the base case?
2. Single node / leaf: What does this node contribute to the result?
3. Subtrees: How should the results from the left and right subtrees be combined?

For example, the following function calculates the total number of nodes:

```c
int countNodes(Node *root) {
    if (root == NULL)
        return 0;

    return 1 + countNodes(root->left)
             + countNodes(root->right);
}
```

## 3.2. Height-balanced tree

A binary tree is height-balanced if the heights of the left and right subtrees differ by at most 1 **at every node**.

```text
abs(height(left) - height(right)) <= 1
```

```text
        Balanced                 Not balanced

           20                          20
          /  \                        /
        10    30                     10
        /                           /
       5                           5
```

Every node in the first tree satisfies the condition. In the second tree, the left subtree of node 20 has height 1 and its right subtree has height -1. The difference is 2, so the tree is not balanced.

Checking only the root is insufficient. Even if the root satisfies the height-difference condition, one of its subtrees may be unbalanced. An empty tree is considered balanced.

> Quick classroom question: If a node has only one child and that child is a leaf, is the node balanced? Consider the height difference.

## Question 3 – Analyze a Binary Search Tree (Hard)

Use your `insert()` function from Question 2 to create two separate BSTs:

```c
int valuesA[] = {50, 30, 70, 20, 40, 60, 80, 35};
int valuesB[] = {50, 30, 70, 20, 40, 80, 10, 90};
```

### Requirements

Implement the following functions using recursion:

```c
int height(Node *root);
int countLeaves(Node *root);
int isBalanced(Node *root);
```

1. `height()` must calculate tree height in terms of edges. Return `-1` for an empty tree.
2. `countLeaves()` must return the total number of nodes with no children. Return `0` for an empty tree.
3. `isBalanced()` must determine whether the entire tree is height-balanced. Return `1` if balanced and `0` otherwise.
4. Analyze both trees separately and print the results using the format below. You may reuse the traversal functions from Question 1.

### Expected output

```text
Tree A:
Height: 3
Leaf count: 4
Balanced: Yes

Tree B:
Height: 3
Leaf count: 3
Balanced: No
```

**Important:** At the root of Tree B, the height difference is 0. Nevertheless, the tree is unbalanced because the height difference at node 70 is 2. This test detects incorrect solutions that check only the root.

### Additional tests

| Input | Height | Leaf count | Balanced |
|---|---:|---:|---|
| Empty tree | -1 | 0 | Yes |
| `{10}` | 0 | 1 | Yes |
| `{10, 20}` | 1 | 1 | Yes |
| `{10, 20, 30, 40}` | 3 | 1 | No |

### Bonus – Balance checking in a single traversal

If `isBalanced()` calls `height()` at every node, some subtrees may be traversed repeatedly. An upper bound on the worst-case time complexity of this approach is `O(n²)`.

Design a helper function that checks balance in a single postorder traversal with `O(n)` time complexity. For example, use `-2` as a special return value to distinguish an unbalanced subtree from a valid height.

---

## General coding rules

- Implement all required tree operations using pointers and recursion.
- Handle `NULL` safely.
- Preserve the function signatures provided in each question.
- It is recommended to release dynamically allocated nodes using `free()` at the end of the program. Release the children before their parent (postorder).
- Submit each question in a separate `.c` file if requested: `question1.c`, `question2.c`, `question3.c`. Common functions may be reused in later questions.

Example compilation command:

```bash
gcc -std=c11 -Wall -Wextra -pedantic question1.c -o question1
```

## Key takeaways

| Concept | Main idea |
|---|---|
| Binary Tree | Every node has at most two children. |
| BST | The left subtree contains smaller values; the right subtree contains greater values. |
| Preorder | Root, Left, Right |
| Inorder | Left, Root, Right; produces sorted output for a BST. |
| Postorder | Left, Right, Root; useful for combining subtree results. |
| Recursion | A base case and decomposition into smaller subproblems. |
| Height | Number of edges on the longest root-to-leaf path. |
| Balance | At every node, the subtree heights differ by at most 1. |
