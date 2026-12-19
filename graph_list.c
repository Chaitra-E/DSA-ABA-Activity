#include <stdio.h>
#include <stdlib.h>

#define MAX 20

struct Node {
    int vertex;
    struct Node* next;
};

struct Node* adj[MAX];
int visited[MAX];
int n;

void addEdge(int u, int v) {
    struct Node* newNode =
        (struct Node*)malloc(sizeof(struct Node));

    newNode->vertex = v;
    newNode->next = adj[u];
    adj[u] = newNode;

    newNode = (struct Node*)malloc(sizeof(struct Node));

    newNode->vertex = u;
    newNode->next = adj[v];
    adj[v] = newNode;
}

void DFS(int vertex) {
    struct Node* temp;

    visited[vertex] = 1;
    printf("%d ", vertex);

    temp = adj[vertex];

    while (temp != NULL) {
        int v = temp->vertex;

        if (!visited[v]) {
            DFS(v);
        }

        temp = temp->next;
    }
}

int main() {
    int edges, u, v, start, i;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        adj[i] = NULL;
        visited[i] = 0;
    }

    printf("Enter number of edges: ");
    scanf("%d", &edges);

    printf("Enter edges (u v):\n");

    for (i = 0; i < edges; i++) {
        scanf("%d %d", &u, &v);
        addEdge(u, v);
    }

    printf("Enter starting vertex: ");
    scanf("%d", &start);

    printf("DFS Traversal: ");
    DFS(start);

    printf("\n");

    return 0;
}