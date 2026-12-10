
#include <stdio.h>

#define MAX 20

int graph[MAX][MAX];
int visited[MAX];
int n;

void addConnection(int a, int b) {
    if (a < 0 || b < 0 || a >= n || b >= n || a == b) {
        printf("Invalid device numbers.\n");
        return;
    }

    graph[a][b] = 1;
    graph[b][a] = 1;

    printf("Connection added successfully.\n");
}

void displayConnections() {
    printf("\nNetwork Connections:\n");

    for (int i = 0; i < n; i++) {
        printf("Device %d: ", i);

        for (int j = 0; j < n; j++) {
            if (graph[i][j]) {
                printf("%d ", j);
            }
        }

        printf("\n");
    }
}

void analyzeDegrees() {
    printf("\nDevice Analysis:\n");

    for (int i = 0; i < n; i++) {
        int degree = 0;

        for (int j = 0; j < n; j++) {
            degree += graph[i][j];
        }

        printf("Device %d - Connections: %d", i, degree);

        if (degree == 0) {
            printf(" (Isolated Device)");
        }

        printf("\n");
    }
}

void dfs(int device) {
    visited[device] = 1;

    for (int i = 0; i < n; i++) {
        if (graph[device][i] && !visited[i]) {
            dfs(i);
        }
    }
}

void checkConnectivity() {
    for (int i = 0; i < n; i++) {
        visited[i] = 0;
    }

    dfs(0);

    int connected = 1;

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            connected = 0;
            break;
        }
    }

    if (connected) {
        printf("\nNetwork is fully connected.\n");
    } else {
        printf("\nNetwork is NOT fully connected.\n");
    }
}

int main() {
    int choice, a, b;

    printf("Enter number of devices (1-%d): ", MAX);
    scanf("%d", &n);

    if (n < 1 || n > MAX) {
        printf("Invalid number of devices.\n");
        return 1;
    }

    do {
        printf("\n===== NETWORK TOPOLOGY ANALYZER =====\n");
        printf("1. Add Connection\n");
        printf("2. Display Connections\n");
        printf("3. Analyze Devices\n");
        printf("4. Check Network Connectivity\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter two device numbers: ");
                scanf("%d %d", &a, &b);
                addConnection(a, b);
                break;

            case 2:
                displayConnections();
                break;

            case 3:
                analyzeDegrees();
                break;

            case 4:
                checkConnectivity();
                break;

            case 5:
                printf("Exiting analyzer...\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 5);

    return 0;
}
