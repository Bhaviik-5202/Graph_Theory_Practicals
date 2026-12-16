#include <stdio.h>

int parent[20];
int treeAdj[20][20];
int path[20];
int pathFound = 0;
int pathLen = 0;

int findParent(int x) {
    while (parent[x] != x) {
        x = parent[x];
    }
    return x;
}

void unionSets(int a, int b) {
    int rootA = findParent(a);
    int rootB = findParent(b);
    parent[rootA] = rootB;
}

void dfsPath(int curr, int target, int visited[], int len, int n) {
    int i;
    visited[curr] = 1;
    path[len] = curr;

    if (curr == target) {
        pathFound = 1;
        pathLen = len + 1;
        return;
    }

    for (i = 0; i < n; i++) {
        if (treeAdj[curr][i] && !visited[i]) {
            dfsPath(i, target, visited, len + 1, n);
            if (pathFound)
                return;
        }
    }
}

int main() {
    int n, m, i, k;
    int edges[20][2];
    int branch[20][2], chord[20][2];
    int b = 0, c = 0;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter number of edges: ");
    scanf("%d", &m);

    printf("Enter edges (u v):\n");
    for (i = 0; i < m; i++) {
        scanf("%d%d", &edges[i][0], &edges[i][1]);
    }

    for (i = 0; i < n; i++) {
        parent[i] = i;
        for (int j = 0; j < n; j++) {
            treeAdj[i][j] = 0;
        }
    }

    for (i = 0; i < m; i++) {
        int u = edges[i][0];
        int v = edges[i][1];

        if (findParent(u) != findParent(v)) {
            unionSets(u, v);
            branch[b][0] = u;
            branch[b][1] = v;
            b++;
            treeAdj[u][v] = 1;
            treeAdj[v][u] = 1;
        } else {
            chord[c][0] = u;
            chord[c][1] = v;
            c++;
        }
    }

    printf("\nBranches:\n");
    for (i = 0; i < b; i++) {
        printf("(%d,%d)\n", branch[i][0], branch[i][1]);
    }

    printf("\nChords:\n");
    for (i = 0; i < c; i++) {
        printf("(%d,%d)\n", chord[i][0], chord[i][1]);
    }

    printf("\nFundamental Circuits:\n");
    for (i = 0; i < c; i++) {
        int u = chord[i][0];
        int v = chord[i][1];

        int visited[20] = {0};
        pathFound = 0;
        pathLen = 0;
        dfsPath(u, v, visited, 0, n);

        printf("C%d = {", i + 1);
        for (k = 0; k < pathLen - 1; k++) {
            printf("(%d,%d), ", path[k], path[k + 1]);
        }
        printf("(%d,%d)}\n", u, v);
    }

    int rank = n - 1;
    int nullity = m - rank;

    printf("\nRank of Graph = %d\n", rank);
    printf("Nullity of Graph = %d\n", nullity);

    if (b == rank) {
        printf("Number of branches (%d) = Rank (%d)\n", b, rank);
    }
    if (c == nullity) {
        printf("Number of chords (%d) = Nullity (%d)\n", c, nullity);
    }

    return 0;
}
