#include <stdio.h>
#include <limits.h>

#define V 5

int minDistance(int dist[], int visited[]) {
    int min = INT_MAX, min_index;
    for (int v = 0; v < V; v++)
        if (visited[v] == 0 && dist[v] <= min) {
            min = dist[v];
            min_index = v;
        }
    return min_index;
}

void printPath(int parent[], int j) {
    if (parent[j] == -1) return;
    printPath(parent, parent[j]);
    printf(" -> %d", j + 1);
}

void printSolution(int dist[], int parent[], int src) {
    printf("Vertex\t Distance\tPath");
    for (int i = 0; i < V; i++) {
        printf("\n%d -> %d\t %d\t\t%d", src + 1, i + 1, dist[i], src + 1);
        printPath(parent, i);
    }
}

void dijkstra(int graph[V][V], int src) {
    int dist[V];
    int visited[V];
    int parent[V];
    for (int i = 0; i < V; i++) {
        dist[i] = INT_MAX;
        visited[i] = 0;
        parent[i] = -1;
    }
    dist[src] = 0;
    for (int count = 0; count < V - 1; count++) {
        int u = minDistance(dist, visited);
        visited[u] = 1;
        for (int v = 0; v < V; v++) {
            if (!visited[v] && graph[u][v] && dist[u] + graph[u][v] < dist[v]) {
                parent[v] = u;
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }
    printSolution(dist, parent, src);
}

int main() {
    int graph[V][V] = {
        {0, 1, 4, 2, 0},
        {1, 0, 3, 7, 0},
        {4, 3, 0, 4, 0},
        {2, 7, 4, 0, 6},
        {0, 0, 0, 6, 0}
    };
    int src;
    printf("Enter the source vertex (1 to %d): ", V);
    scanf("%d", &src);
    dijkstra(graph, src - 1);
    return 0;
}
