#include <stdio.h>

int n, m;
int graph[20][20];
int tree[20][20];
int visited[20];
int parent[20];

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

void dfs(int curr, int adjMatrix[20][20], int ignoreVertex) {
    int i;
    visited[curr] = 1;
    for (i = 0; i < n; i++) {
        if (i != ignoreVertex && adjMatrix[curr][i] && !visited[i]) {
            dfs(i, adjMatrix, ignoreVertex);
        }
    }
}

int isConnected(int adjMatrix[20][20]) {
    int i;
    for (i = 0; i < n; i++)
        visited[i] = 0;
    dfs(0, adjMatrix, -1);
    for (i = 0; i < n; i++) {
        if (!visited[i])
            return 0;
    }
    return 1;
}

int getVertexConnectivity() {
    int i, j, k, start;

    if (!isConnected(graph))
        return 0;

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++)
            visited[j] = 0;
        start = (i == 0) ? 1 : 0;
        dfs(start, graph, i);

        for (j = 0; j < n; j++) {
            if (j != i && !visited[j]) {
                return 1;
            }
        }
    }

    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            for (k = 0; k < n; k++)
                visited[k] = 0;
            start = 0;
            while (start == i || start == j)
                start++;

            visited[i] = 1;
            visited[j] = 1;
            dfs(start, graph, -1);

            for (k = 0; k < n; k++) {
                if (k != i && k != j && !visited[k]) {
                    return 2;
                }
            }
        }
    }

    return 3;
}

int getEdgeConnectivity(int edges[40][2]) {
    int i, j;

    if (!isConnected(graph))
        return 0;

    for (i = 0; i < m; i++) {
        int u = edges[i][0];
        int v = edges[i][1];
        graph[u][v] = graph[v][u] = 0;

        int conn = isConnected(graph);
        graph[u][v] = graph[v][u] = 1;

        if (!conn)
            return 1;
    }

    for (i = 0; i < m; i++) {
        for (j = i + 1; j < m; j++) {
            int u1 = edges[i][0], v1 = edges[i][1];
            int u2 = edges[j][0], v2 = edges[j][1];
            graph[u1][v1] = graph[v1][u1] = 0;
            graph[u2][v2] = graph[v2][u2] = 0;

            int conn = isConnected(graph);
            graph[u1][v1] = graph[v1][u1] = 1;
            graph[u2][v2] = graph[v2][u2] = 1;

            if (!conn)
                return 2;
        }
    }

    return 3;
}

int main() {
    int i, j, k;
    int edges[40][2];
    int branches[20][2];
    int branchCount = 0;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter number of edges: ");
    scanf("%d", &m);

    for (i = 0; i < n; i++) {
        parent[i] = i;
    }

    printf("Enter edges (u v):\n");
    for (i = 0; i < m; i++) {
        scanf("%d%d", &edges[i][0], &edges[i][1]);
        int u = edges[i][0];
        int v = edges[i][1];
        graph[u][v] = 1;
        graph[v][u] = 1;

        if (findParent(u) != findParent(v)) {
            unionSets(u, v);
            tree[u][v] = 1;
            tree[v][u] = 1;
            branches[branchCount][0] = u;
            branches[branchCount][1] = v;
            branchCount++;
        }
    }

    int vertexConn = getVertexConnectivity();
    int edgeConn = getEdgeConnectivity(edges);

    printf("\n1. Vertex Connectivity k(G) = %d\n", vertexConn);
    printf("2. Edge Connectivity lambda(G) = %d\n", edgeConn);

    printf("\n3. Fundamental Cut-Sets:\n");
    for (k = 0; k < branchCount; k++) {
        int u = branches[k][0];
        int v = branches[k][1];

        tree[u][v] = tree[v][u] = 0;

        for (i = 0; i < n; i++)
            visited[i] = 0;
        dfs(u, tree, -1);

        printf("Cut-Set for branch (%d,%d) : {(%d,%d)", u, v, u, v);
        for (i = 0; i < n; i++) {
            for (j = i + 1; j < n; j++) {
                if (graph[i][j] && !tree[i][j] && !(i == u && j == v) && !(i == v && j == u)) {
                    if (visited[i] != visited[j]) {
                        printf(", (%d,%d)", i, j);
                    }
                }
            }
        }
        printf("}\n");

        tree[u][v] = tree[v][u] = 1;
    }

    printf("\n4. Graph Classification:\n");
    if (vertexConn <= 1) {
        printf("The graph is SEPARABLE.\n");
    } else {
        printf("The graph is NON-SEPARABLE.\n");
    }

    return 0;
}
