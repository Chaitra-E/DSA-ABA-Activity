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

int getNPL(struct Node* node) {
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

    if (getNPL(h1->left) < getNPL(h1->right)) {
        temp = h1->left;
        h1->left = h1->right;
        h1->right = temp;
    }

    h1->npl = getNPL(h1->right) + 1;

    return h1;
}

struct Node* insert(struct Node* root, int value) {
    struct Node* newNode = createNode(value);
    return merge(root, newNode);
}

struct Node* deleteMin(struct Node* root) {
    struct Node* temp;

    if (root == NULL) {
        printf("Heap is empty!\n");
        return NULL;
    }

    printf("Deleted minimum: %d\n", root->data);

    temp = merge(root->left, root->right);
    free(root);

    return temp;
}

void display(struct Node* root) {
    if (root != NULL) {
        printf("%d ", root->data);
        display(root->left);
        display(root->right);
    }
}

int main() {
    struct Node* root = NULL;
    int choice, value;

    while (1) {
        printf("\n1. Insert");
        printf("\n2. Delete Minimum");
        printf("\n3. Display");
        printf("\n4. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                root = insert(root, value);
                break;

            case 2:
                root = deleteMin(root);
                break;

            case 3:
                printf("Leftist Heap: ");
                display(root);
                printf("\n");
                break;

            case 4:
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}