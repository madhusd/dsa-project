#include <stdio.h>
#include "graph.h"

static int findVertexIndex(const RoadGraph* g, int zoneId) {
    for (int i = 0; i < g->numVertices; i++) {
        if (g->zoneIds[i] == zoneId) {
            return i;
        }
    }
    return -1;
}

void initGraph(RoadGraph* g) {
    g->numVertices = 0;
    for (int i = 0; i < MAX_ZONES; i++) {
        g->zoneIds[i] = -1;
        for (int j = 0; j < MAX_ZONES; j++) {
            g->adjMatrix[i][j] = (i == j) ? 0 : GRAPH_INF;
        }
    }
}

int addGraphVertex(RoadGraph* g, int zoneId) {
    if (findVertexIndex(g, zoneId) != -1) {
        return 1; /* Already exists */
    }
    if (g->numVertices >= MAX_ZONES) {
        return 0; /* Graph capacity reached */
    }

    int idx = g->numVertices;
    g->zoneIds[idx] = zoneId;
    g->numVertices++;
    return 1;
}

int addRoad(RoadGraph* g, int zoneA, int zoneB, int distance) {
    if (distance <= 0 || zoneA == zoneB) {
        return 0;
    }

    int u = findVertexIndex(g, zoneA);
    int v = findVertexIndex(g, zoneB);
    if (u == -1 || v == -1) {
        return 0;
    }

    g->adjMatrix[u][v] = distance;
    g->adjMatrix[v][u] = distance;
    return 1;
}

void displayRoadNetwork(const RoadGraph* g) {
    if (g->numVertices == 0) {
        printf("\n[Graph] Road network is empty.\n");
        return;
    }

    printf("\n--- Road Network (Weighted Graph Edges) ---\n");
    int hasEdge = 0;
    for (int i = 0; i < g->numVertices; i++) {
        for (int j = i + 1; j < g->numVertices; j++) {
            if (g->adjMatrix[i][j] < GRAPH_INF) {
                printf("  Zone %d <---> Zone %d : %d km\n",
                       g->zoneIds[i], g->zoneIds[j], g->adjMatrix[i][j]);
                hasEdge = 1;
            }
        }
    }

    if (!hasEdge) {
        printf("  No roads connected yet.\n");
    }
}

int findShortestRoute(const RoadGraph* g, int startZoneId, int endZoneId, int printPath) {
    int src = findVertexIndex(g, startZoneId);
    int dest = findVertexIndex(g, endZoneId);

    if (src == -1 || dest == -1) {
        if (printPath) {
            printf("\n[Error] One or both zone IDs do not exist in the road graph.\n");
        }
        return -1;
    }

    int n = g->numVertices;
    int dist[MAX_ZONES];
    int visited[MAX_ZONES];
    int parent[MAX_ZONES];

    for (int i = 0; i < n; i++) {
        dist[i] = GRAPH_INF;
        visited[i] = 0;
        parent[i] = -1;
    }
    dist[src] = 0;

    /* Dijkstra's algorithm: pick the unvisited vertex with minimum distance */
    for (int count = 0; count < n - 1; count++) {
        int minDist = GRAPH_INF;
        int u = -1;

        for (int v = 0; v < n; v++) {
            if (!visited[v] && dist[v] < minDist) {
                minDist = dist[v];
                u = v;
            }
        }

        if (u == -1) {
            break; /* Remaining vertices are unreachable */
        }

        visited[u] = 1;
        if (u == dest) {
            break;
        }

        /* Relax adjacent edges of u */
        for (int v = 0; v < n; v++) {
            if (!visited[v] && g->adjMatrix[u][v] < GRAPH_INF) {
                int newDist = dist[u] + g->adjMatrix[u][v];
                if (newDist < dist[v]) {
                    dist[v] = newDist;
                    parent[v] = u;
                }
            }
        }
    }

    if (dist[dest] >= GRAPH_INF) {
        if (printPath) {
            printf("\n[Graph] No road path found between Zone %d and Zone %d.\n",
                   startZoneId, endZoneId);
        }
        return -1;
    }

    if (printPath) {
        int path[MAX_ZONES];
        int pathLen = 0;
        int curr = dest;
        while (curr != -1) {
            path[pathLen++] = g->zoneIds[curr];
            curr = parent[curr];
        }

        printf("\n=== Shortest Route (Dijkstra's Algorithm) ===\n");
        printf("From Zone %d to Zone %d\n", startZoneId, endZoneId);
        printf("Shortest Path : ");
        for (int i = pathLen - 1; i >= 0; i--) {
            printf("%d", path[i]);
            if (i > 0) {
                printf(" -> ");
            }
        }
        printf("\nTotal Distance: %d km\n", dist[dest]);
    }

    return dist[dest];
}
