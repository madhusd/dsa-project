#ifndef GRAPH_H
#define GRAPH_H

#define MAX_ZONES 15
#define GRAPH_INF 999999

/*
 * RoadGraph represents geographical zones as vertices and roads as
 * weighted undirected edges using an adjacency matrix.
 */
typedef struct {
    int zoneIds[MAX_ZONES];
    int adjMatrix[MAX_ZONES][MAX_ZONES];
    int numVertices;
} RoadGraph;

/* Initializes an empty road network graph */
void initGraph(RoadGraph* g);

/* Registers a zone ID as a vertex in the graph */
int addGraphVertex(RoadGraph* g, int zoneId);

/* Adds an undirected weighted road between two existing zone IDs */
int addRoad(RoadGraph* g, int zoneA, int zoneB, int distance);

/* Displays all vertices and weighted road edges */
void displayRoadNetwork(const RoadGraph* g);

/*
 * Runs Dijkstra's algorithm to find the shortest path between startZoneId and endZoneId.
 * Returns the shortest distance, or -1 if unreachable/invalid.
 * If printPath is non-zero, prints the full shortest route to the console.
 */
int findShortestRoute(const RoadGraph* g, int startZoneId, int endZoneId, int printPath);

#endif
