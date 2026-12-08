#include <stdio.h>

#define MAX 20

void dfs(int adj[MAX][MAX], int visited[MAX], int n, int current) {
    visited[current] = 1;

    for (int i = 0; i < n; i++) {
        if (adj[current][i] == 1 && !visited[i]) {
            dfs(adj, visited, n, i);
        }
    }
}

int main() {
    int n, count = 0;
    int adj[MAX][MAX], visited[MAX] = {0};

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix (%dx%d):\n", n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &adj[i][j]);
        }
    }

    // Start DFS from vertex 0
    dfs(adj, visited, n, 0);

    // Count how many vertices were reached
    for (int i = 0; i < n; i++) {
        if (visited[i] == 1) {
            count++;
        }
    }

    if (count == n) {
        printf("The given graph is CONNECTED.\n");
    } else {
        printf("The given graph is NOT CONNECTED.\n");
    }

    return 0;
}
+
