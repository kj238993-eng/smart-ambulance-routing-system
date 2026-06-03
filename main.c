#include <stdio.h>
#include <stdlib.h>

#define INF 9999
#define N 6

// Node long names for display
const char* nodeNames[N] = {
    "Ambulance Station",
    "Kathgodam",
    "Tikonia Chauraha",
    "Mukhani",
    "Sushila Tiwari Hospital",
    "Base Hospital"
};

// Node short names
const char* nodeShort[N] = {
    "Stn", "Kath", "Tikon", "Mukh", "Sush", "Base"
};

// Edge list: {Source, Destination, Distance in km}
int edges[9][3] = {
    {0, 1, 4}, {0, 2, 7},
    {1, 2, 3}, {1, 3, 6},
    {2, 3, 4}, {2, 4, 5},
    {3, 4, 3}, {3, 5, 6},
    {4, 5, 4}
};

double trafficMult(int choice) {
    if (choice == 1) return 1.0;  // LOW Traffic
    if (choice == 2) return 1.5;  // MEDIUM Traffic
    if (choice == 3) return 2.5;  // HIGH Traffic
    return 1.0;
}

int main() {
    double w[N][N];
    double dist[N][N];
    int next_node[N][N];
    int trafficChoices[9];
    int startNode;

    printf("=========================================================\n");
    printf("    SMART AMBULANCE ROUTING SYSTEM - HALDWANI NETWORK    \n");
    printf("=========================================================\n\n");

    // 1. Initialize weight matrix
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i == j) w[i][j] = 0.0;
            else w[i][j] = INF;
        }
    }

    // 2. Input Traffic conditions & calculate costs
    printf("--- STEP 1: Enter Traffic Conditions (1:Low, 2:Medium, 3:High) ---\n");
    for (int i = 0; i < 9; i++) {
        int u = edges[i][0];
        int v = edges[i][1];
        int baseDist = edges[i][2];
        
        printf("Road: %s -> %s (%d km) traffic level (1-3): ", nodeNames[u], nodeNames[v], baseDist);
        scanf("%d", &trafficChoices[i]);
        if (trafficChoices[i] < 1 || trafficChoices[i] > 3) {
            trafficChoices[i] = 1; // Fallback to low traffic
        }

        double cost = baseDist * trafficMult(trafficChoices[i]);
        w[u][v] = cost;
        w[v][u] = cost; // Undirected graph
    }

    // 3. Initialize distance and path tracking matrices
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            dist[i][j] = w[i][j];
            if (i != j && w[i][j] < INF) {
                next_node[i][j] = j;
            } else {
                next_node[i][j] = -1;
            }
        }
    }

    // 4. Input Ambulance starting location
    printf("\n--- STEP 2: Select Ambulance Location (0:Station, 1:Kathgodam, 2:Tikonia, 3:Mukhani) ---\n");
    printf("Select start node: ");
    scanf("%d", &startNode);
    if (startNode < 0 || startNode > 3) {
        printf("Invalid choice! Defaulting to Node 0.\n");
        startNode = 0;
    }

    // 5. Run Floyd-Warshall Algorithm (Dynamic Programming Loops)
    for (int k = 0; k < N; k++) {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (dist[i][k] != INF && dist[k][j] != INF) {
                    if (dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                        next_node[i][j] = next_node[i][k];
                    }
                }
            }
        }
    }

    // 6. Find Nearest Hospital
    int targetHospital = -1;
    double minCost = INF;
    if (dist[startNode][4] < minCost) {
        minCost = dist[startNode][4];
        targetHospital = 4; // Sushila Tiwari
    }
    if (dist[startNode][5] < minCost) {
        minCost = dist[startNode][5];
        targetHospital = 5; // Base Hospital
    }

    // 7. Reconstruct path and Print results
    printf("\n=================== SOLVER RESULTS ===================\n");
    printf("Ambulance Start Node : Node %d (%s)\n", startNode, nodeNames[startNode]);
    printf("Nearest Hospital Node: Node %d (%s)\n", targetHospital, nodeNames[targetHospital]);
    printf("Total Cost (Traffic Adjusted): %.1f km\n", minCost);
    
    printf("Optimal Path Sequence: %s", nodeShort[startNode]);
    int curr = startNode;
    while (curr != targetHospital) {
        curr = next_node[curr][targetHospital];
        printf(" -> %s", nodeShort[curr]);
    }
    printf("\n======================================================\n");

    return 0;
}