#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
    int leftThread, rightThread;
};

struct Node* createNode(int value) {
    struct Node* newNode =
        (struct Node*)malloc(sizeof(struct Node));

    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->leftThread = 1;
    newNode->rightThread = 1;

    return newNode;
}

struct Node* insert(struct Node* root, int value) {
    struct Node *parent = NULL, *current = root;

    while (current != NULL) {
        if (value == current->data)
            return root;

        parent = current;

        if (value < current->data) {
            if (current->leftThread == 0)
                current = current->left;
            else
                break;
        } else {
            if (current->rightThread == 0)
                current = current->right;
            else
                break;
        }
    }

    struct Node* newNode = createNode(value);

    if (parent == NULL) {
        root = newNode;
    } else if (value < parent->data) {
        newNode->left = parent->left;
        newNode->right = parent;
        parent->leftThread = 0;
        parent->left = newNode;
    } else {
        newNode->left = parent;
        newNode->right = parent->right;
        parent->rightThread = 0;
        parent->right = newNode;
    }

    return root;
}

struct Node* leftMost(struct Node* node) {
    if (node == NULL)
        return NULL;

    while (node->leftThread == 0)
        node = node->left;

    return node;
}

void inorder(struct Node* root) {
    struct Node* current = leftMost(root);

    while (current != NULL) {
        printf("%d ", current->data);

        if (current->rightThread == 1)
            current = current->right;
        else
            current = leftMost(current->right);
    }
}

int main() {
    struct Node* root = NULL;
    int n, value, i;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter value: ");
        scanf("%d", &value);
        root = insert(root, value);
    }

    printf("\nInorder Traversal of Threaded Binary Tree:\n");
    inorder(root);

    printf("\n");

    return 0;
}