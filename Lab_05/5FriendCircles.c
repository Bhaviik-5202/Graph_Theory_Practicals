#include <stdio.h>

int n;
int adj[20][20];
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
    int i, j, count = 0;

    printf("Enter number of people: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            scanf("%d", &adj[i][j]);
        }
    }

    for (i = 0; i < n; i++) {
        if (!visited[i]) {
            count++;
            dfs(i);
        }
    }

    printf("Total Friend Circles: %d\n", count);

    return 0;
}
