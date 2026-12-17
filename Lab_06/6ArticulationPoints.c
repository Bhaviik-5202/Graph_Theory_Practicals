#include <stdio.h>

int n, m;
int adj[20][20];
int visited[20];

void dfs(int v, int skip) {
    int i;
    visited[v] = 1;
    for (i = 0; i < n; i++) {
        if (i != skip && adj[v][i] && !visited[i]) {
            dfs(i, skip);
        }
    }
}

int main() {
    int i, j, u, v;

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

    printf("\nArticulation Points:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            visited[j] = 0;
        }

        int start = (i == 0) ? 1 : 0;
        dfs(start, i);

        int cut = 0;
        for (j = 0; j < n; j++) {
            if (j != i && !visited[j]) {
                cut = 1;
                break;
            }
        }
        if (cut) {
            printf("Vertex %d\n", i);
        }
    }

    return 0;
}
