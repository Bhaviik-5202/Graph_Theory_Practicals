#include <stdio.h>

int n, m;
int adj[20][20];
int visited[20];
int queue[20];
int front = 0, rear = 0;

void bfs(int start) {
    int i, curr;
    visited[start] = 1;
    queue[rear++] = start;

    printf("BFS Traversal: ");
    while (front < rear) {
        curr = queue[front++];
        printf("%d ", curr);

        for (i = 0; i < n; i++) {
            if (adj[curr][i] && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
    printf("\n");
}

int main() {
    int i, u, v;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter number of edges: ");
    scanf("%d", &m);

    printf("Enter edges (u v):\n");
    for (i = 0; i < m; i++) {
        scanf("%d%d", &u, &v);
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    bfs(0);

    return 0;
}
