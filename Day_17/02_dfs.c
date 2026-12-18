// DFS (Depth First Search) on a graph stored as an adjacency matrix:
// go as deep as possible along one path, then come back and try the next neighbour
#include <stdio.h>

#define MAX 10

int adj[MAX][MAX];                     // global: every cell starts as 0 (no edge)
int n;                                 // number of vertices: 0 to n - 1
int visited[MAX];                      // 1 = already seen in this search

void addEdge(int u, int v) {
    adj[u][v] = 1;
    adj[v][u] = 1;
}

void resetVisited() {
    for(int i = 0; i < n; i++) {
        visited[i] = 0;
    }
}

// prints the vertices in DFS order from v
// (use recursion: the call stack remembers where to come back)
void dfs(int v) {
    visited[v] = 1;
    printf("%d ", v);
    for(int j = 0; j < n; j++) {
        if(adj[v][j] == 1 && visited[j] == 0) {
            dfs(j);                            // go deep from j first, then come back to v
        }
    }
}

int main() {
    /*
               1 ------- 2
             /   \         \
           0       3 ------- 5
             \   /
               4
    */

    n = 6;
    addEdge(0, 1);
    addEdge(0, 4);
    addEdge(1, 2);
    addEdge(1, 3);
    addEdge(2, 5);
    addEdge(3, 4);
    addEdge(3, 5);

    printf("DFS from 0: ");
    resetVisited();
    dfs(0);                    // 0 1 2 5 3 4
    printf("\n");

    printf("DFS from 3: ");
    resetVisited();
    dfs(3);                    // 3 1 0 4 2 5
    printf("\n");

    return 0;
}
