#include <stdio.h>
#include <limits.h>

#define V 8

// Hospital names
char *hospitals[V] = {
    "CGU",
    "Apollo Hospitals",
    "Manipal Hospitals",
    "SUM Ultimate",
    "Utkal Hospital",
    "Care Hospital",
    "Vivekanand Hospital",
    "Sparsh Hospital"
};

// REALISTIC GEOGRAPHIC GRAPH (in approximate km)
int graph[V][V] = {
    // CGU, Apo, Man, SUM, Utk, Car, Viv, Spa
    {   0,   0,   6,   8,   0,   0,   0,   0}, // 0: CGU
    {   0,   0,   0,   0,   0,   2,   0,   3}, // 1: Apollo
    {   6,   0,   0,   2,   0,   0,   3,   0}, // 2: Manipal
    {   8,   0,   2,   0,   5,   0,   3,   0}, // 3: SUM Ultimate
    {   0,   0,   0,   5,   0,   2,   5,   2}, // 4: Utkal Hospital
    {   0,   2,   0,   0,   2,   0,   0,   1}, // 5: Care Hospital
    {   0,   0,   3,   3,   5,   0,   0,   0}, // 6: Vivekanand Hospital
    {   0,   3,   0,   0,   2,   1,   0,   0}  // 7: Sparsh Hospital
};

int minDistance(int dist[], int visited[]) {
    int min = INT_MAX, index;
    for (int i = 0; i < V; i++) {
        if (!visited[i] && dist[i] <= min) {
            min = dist[i];
            index = i;
        }
    }
    return index;
}

void saveToJS(int path[], int length, int distance, int src, int dest) {
    FILE *file = fopen("output/path_data.js", "w"); // Ensure it saves to output folder
    if (!file) {
        // Fallback if output folder doesn't exist
        file = fopen("path_data.js", "w"); 
    }
    if (!file) {
        printf("Error creating JS file\n");
        return;
    }

    fprintf(file, "const pathData = {\n");
    fprintf(file, "  \"source\": \"%s\",\n", hospitals[src]);
    fprintf(file, "  \"destination\": \"%s\",\n", hospitals[dest]);
    fprintf(file, "  \"path\": [");

    for (int i = length - 1; i >= 0; i--) {
        fprintf(file, "\"%s\"", hospitals[path[i]]);
        if (i != 0) fprintf(file, ", ");
    }

    fprintf(file, "],\n");
    fprintf(file, "  \"distance\": %d\n", distance);
    fprintf(file, "};\n");

    fclose(file);
}

void findNearestFromSource(int src) {
    int dist[V], visited[V], parent[V];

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
            if (!visited[v] && graph[u][v] && dist[u] != INT_MAX && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }

    int nearest_dest = -1;
    int min_d = INT_MAX;
    for (int i = 0; i < V; i++) {
        if (i != src && dist[i] < min_d && dist[i] != INT_MAX) {
            min_d = dist[i];
            nearest_dest = i;
        }
    }

    if (nearest_dest == -1) {
        printf("No reachable hospitals found.\n");
        return;
    }

    int path[V], index = 0;
    for (int v = nearest_dest; v != -1; v = parent[v]) {
        path[index++] = v;
    }

    printf("\nSource: %s\n", hospitals[src]);
    printf("Nearest Hospital: %s\n", hospitals[nearest_dest]);
    printf("Total Distance: %d km\n", dist[nearest_dest]);

    saveToJS(path, index, dist[nearest_dest], src, nearest_dest);
}

int main() {
    int src = 0; // 0 = CGU
    printf("Executing Dijkstra's Algorithm...\n");
    findNearestFromSource(src);
    printf("✅ path_data.js generated successfully!\n");
    return 0;
}