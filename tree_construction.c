#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left;
    struct Node *right;
};

// Create new node
struct Node* createNode(int value) {
    struct Node* newNode =
        (struct Node*)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

// Construct tree using level order
struct Node* buildTree(int values[], int n, int i) {
    struct Node* root;

    if (i >= n)
        return NULL;

    root = createNode(values[i]);

    root->left = buildTree(values, n, 2 * i + 1);
    root->right = buildTree(values, n, 2 * i + 2);

    return root;
}

// Inorder traversal
void inorder(struct Node* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

// Preorder traversal
void preorder(struct Node* root) {
    if (root != NULL) {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

// Postorder traversal
void postorder(struct Node* root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
    }
}

// Count leaf nodes
int countLeaves(struct Node* root) {
    if (root == NULL)
        return 0;

    if (root->left == NULL && root->right == NULL)
        return 1;

    return countLeaves(root->left) +
           countLeaves(root->right);
}

// Find height of binary tree
int height(struct Node* root) {
    if (root == NULL)
        return 0;

    int leftHeight = height(root->left);
    int rightHeight = height(root->right);

    if (leftHeight > rightHeight)
        return leftHeight + 1;

    return rightHeight + 1;
}

// Free allocated memory
void freeTree(struct Node* root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

// Main function
int main() {
    int n, i;
    int values[100];
    struct Node* root;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    if (n <= 0 || n > 100) {
        printf("Invalid number of nodes!\n");
        return 1;
    }

    printf("Enter node values in level order:\n");

    for (i = 0; i < n; i++)
        scanf("%d", &values[i]);

    root = buildTree(values, n, 0);

    printf("\nConstructed Binary Tree\n");

    printf("Inorder Traversal: ");
    inorder(root);

    printf("\nPreorder Traversal: ");
    preorder(root);

    printf("\nPostorder Traversal: ");
    postorder(root);

    printf("\nNumber of Leaf Nodes: %d",
           countLeaves(root));

    printf("\nHeight of Binary Tree: %d\n",
           height(root));

    freeTree(root);

    return 0;
}
