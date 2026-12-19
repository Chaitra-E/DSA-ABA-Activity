#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    int npl;
    struct Node *left, *right;
};

struct Node* createNode(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));

    newNode->data = value;
    newNode->npl = 0;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

int npl(struct Node* node) {
    if (node == NULL)
        return -1;

    return node->npl;
}

struct Node* merge(struct Node* h1, struct Node* h2) {
    struct Node* temp;

    if (h1 == NULL)
        return h2;

    if (h2 == NULL)
        return h1;

    if (h1->data > h2->data) {
        temp = h1;
        h1 = h2;
        h2 = temp;
    }

    h1->right = merge(h1->right, h2);

    if (npl(h1->left) < npl(h1->right)) {
        temp = h1->left;
        h1->left = h1->right;
        h1->right = temp;
    }

    h1->npl = npl(h1->right) + 1;

    return h1;
}

struct Node* insert(struct Node* root, int value) {
    return merge(root, createNode(value));
}

int findMin(struct Node* root) {
    return root->data;
}

void preorder(struct Node* root) {
    if (root != NULL) {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

int main() {
    struct Node* root = NULL;
    int n, value, i;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter value: ");
        scanf("%d", &value);

        root = insert(root, value);
    }

    printf("\nLeftist Heap in Preorder: ");
    preorder(root);

    if (root != NULL)
        printf("\nMinimum element: %d\n", findMin(root));
    else
        printf("\nHeap is empty\n");

    return 0;
}