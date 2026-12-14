#include <stdio.h>

#define INF 9999

int n, m;
int adj[20][20];
int dist[20][20];
int degree[20];
int visited[20];

void dfs(int v) {
    visited[v] = 1;
    for (int i = 0; i < n; i++) {
        if (adj[v][i] && !visited[i]) {
            dfs(i);
        }
    }
}

int main() {
    int i, j, k, u, v;
    int ecc[20];
    int minEcc = INF;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter number of edges: ");
    scanf("%d", &m);

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (i == j)
                dist[i][j] = 0;
            else
                dist[i][j] = INF;
        }
    }

    printf("Enter edges (u v):\n");
    for (i = 0; i < m; i++) {
        scanf("%d%d", &u, &v);
        adj[u][v] = 1;
        adj[v][u] = 1;
        degree[u]++;
        degree[v]++;
        dist[u][v] = 1;
        dist[v][u] = 1;
    }

    printf("\n1. Pendent Vertices:\n");
    for (i = 0; i < n; i++) {
        if (degree[i] == 1) {
            printf("%d ", i);
        }
    }
    printf("\n");

    printf("\n2. Degree of each vertex:\n");
    for (i = 0; i < n; i++) {
        printf("Vertex %d = %d\n", i, degree[i]);
    }

    for (k = 0; k < n; k++) {
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                if (dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }

    printf("\n3. Distance Matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%3d ", dist[i][j]);
        }
        printf("\n");
    }

    printf("\n4. Eccentricity of each vertex:\n");
    for (i = 0; i < n; i++) {
        ecc[i] = 0;
        for (j = 0; j < n; j++) {
            if (dist[i][j] > ecc[i]) {
                ecc[i] = dist[i][j];
            }
        }
        printf("Vertex %d = %d\n", i, ecc[i]);
        if (ecc[i] < minEcc) {
            minEcc = ecc[i];
        }
    }

    printf("\n5. Center of Tree:\n");
    for (i = 0; i < n; i++) {
        if (ecc[i] == minEcc) {
            printf("%d ", i);
        }
    }
    printf("\n");

    dfs(0);
    int connected = 1;
    for (i = 0; i < n; i++) {
        if (!visited[i]) {
            connected = 0;
            break;
        }
    }

    printf("\n6. Verification:\n");
    if (connected && m == n - 1) {
        printf("Graph is a Tree\n");
    } else {
        printf("Graph is NOT a Tree\n");
    }

    return 0;
}
