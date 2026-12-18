// BFS (Breadth First Search) on a graph stored as an adjacency matrix:
// visit the start vertex, then all its neighbours, then their neighbours ... (level by level)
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

// prints the vertices in BFS order from start
// (use a queue; mark a vertex visited when it joins the queue)
void bfs(int start) {
    int queue[MAX], front = 0, rear = 0;       // every vertex joins at most once, so MAX is enough
    visited[start] = 1;
    queue[rear++] = start;                     // enqueue the start vertex
    while(front < rear) {
        int v = queue[front++];                // dequeue the front vertex
        printf("%d ", v);
        for(int j = 0; j < n; j++) {
            if(adj[v][j] == 1 && visited[j] == 0) {
                visited[j] = 1;                // mark when it joins the queue, so it joins only once
                queue[rear++] = j;
            }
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

    printf("BFS from 0: ");
    resetVisited();
    bfs(0);                    // 0 1 4 2 3 5
    printf("\n");

    printf("BFS from 3: ");
    resetVisited();
    bfs(3);                    // 3 1 4 5 0 2
    printf("\n");

    return 0;
}
