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
    struct Node *parent = NULL;
    struct Node *current = root;

    while (current != NULL) {
        parent = current;

        if (value < current->data) {
            if (current->leftThread == 0)
                current = current->left;
            else
                break;
        } else if (value > current->data) {
            if (current->rightThread == 0)
                current = current->right;
            else
                break;
        } else {
            return root;
        }
    }

    struct Node* newNode = createNode(value);

    if (parent == NULL) {
        root = newNode;
    } else if (value < parent->data) {
        newNode->left = parent->left;
        newNode->right = parent;
        parent->left = newNode;
        parent->leftThread = 0;
    } else {
        newNode->left = parent;
        newNode->right = parent->right;
        parent->right = newNode;
        parent->rightThread = 0;
    }

    return root;
}

void search(struct Node* root, int key) {
    struct Node* current = root;

    while (current != NULL) {
        if (key == current->data) {
            printf("%d found in the tree\n", key);
            return;
        }

        if (key < current->data) {
            if (current->leftThread == 1)
                break;
            current = current->left;
        } else {
            if (current->rightThread == 1)
                break;
            current = current->right;
        }
    }

    printf("%d not found in the tree\n", key);
}

int main() {
    struct Node* root = NULL;
    int n, value, key, i;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter value: ");
        scanf("%d", &value);
        root = insert(root, value);
    }

    printf("Enter element to search: ");
    scanf("%d", &key);

    search(root, key);

    return 0;
}