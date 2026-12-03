#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOCATIONS 20
#define NAME_LEN 40
#define CODE_LEN 10
#define CAT_LEN 24
#define LOG_FILE "route_queries_log.csv"

/* Data structure representing a campus building or landmark */
typedef struct {
    int id;
    char code[CODE_LEN];
    char name[NAME_LEN];
    char category[CAT_LEN];
} Location;

/* Linear array-based FIFO queue for Breadth-First Search */
typedef struct {
    int items[MAX_LOCATIONS];
    int front;
    int rear;
} Queue;

/* Campus graph stored as an adjacency matrix with location metadata */
typedef struct {
    int numLocations;
    int numEdges;
    Location locations[MAX_LOCATIONS];
    int adjMatrix[MAX_LOCATIONS][MAX_LOCATIONS];
} CampusGraph;

/* ---------------- Queue Operations ---------------- */

void initQueue(Queue *q) {
    q->front = -1;
    q->rear = -1;
}

int isQueueEmpty(const Queue *q) {
    return q->front == -1 || q->front > q->rear;
}

int isQueueFull(const Queue *q) {
    return q->rear == MAX_LOCATIONS - 1;
}

int enqueue(Queue *q, int value) {
    if (isQueueFull(q)) {
        return 0;
    }
    if (q->front == -1) {
        q->front = 0;
    }
    q->items[++(q->rear)] = value;
    return 1;
}

int dequeue(Queue *q) {
    if (isQueueEmpty(q)) {
        return -1;
    }
    int item = q->items[(q->front)++];
    if (q->front > q->rear) {
        initQueue(q);
    }
    return item;
}

/* ---------------- Input & Logging Helpers ---------------- */

/* Reads a single integer safely from stdin; returns 1 on success, 0 on bad input */
int readInt(const char *prompt, int *outValue) {
    char buffer[128];
    char *endPtr;
    long val;

    printf("%s", prompt);
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return 0;
    }

    /* Trim leading whitespace */
    char *start = buffer;
    while (*start && isspace((unsigned char)*start)) {
        start++;
    }
    if (*start == '\0') {
        return 0;
    }

    val = strtol(start, &endPtr, 10);
    while (*endPtr && isspace((unsigned char)*endPtr)) {
        endPtr++;
    }
    if (*endPtr != '\0') {
        return 0;
    }

    *outValue = (int)val;
    return 1;
}

void getCurrentTimestamp(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *tmInfo = localtime(&now);
    if (tmInfo != NULL) {
        strftime(buffer, size, "%d-%m-%Y %H:%M", tmInfo);
    } else {
        snprintf(buffer, size, "00-00-0000 00:00");
    }
}

void saveQueryToFile(const char *queryType, const char *sourceName,
                     const char *destName, const char *resultSummary) {
    FILE *fp = fopen(LOG_FILE, "a");
    char timestamp[32];
    if (fp == NULL) {
        printf("Warning: Could not write query to log file (%s).\n", LOG_FILE);
        return;
    }
    getCurrentTimestamp(timestamp, sizeof(timestamp));
    fprintf(fp, "%s,%s,%s,%s,%s\n",
            queryType, sourceName, destName, resultSummary, timestamp);
    fclose(fp);
}

/* ---------------- Graph Initialization & Management ---------------- */

void initGraph(CampusGraph *g) {
    g->numLocations = 0;
    g->numEdges = 0;
    for (int i = 0; i < MAX_LOCATIONS; i++) {
        for (int j = 0; j < MAX_LOCATIONS; j++) {
            g->adjMatrix[i][j] = 0;
        }
    }
}

int addLocation(CampusGraph *g, const char *code, const char *name, const char *category) {
    if (g->numLocations >= MAX_LOCATIONS) {
        return -1;
    }
    int idx = g->numLocations;
    g->locations[idx].id = idx;
    snprintf(g->locations[idx].code, CODE_LEN, "%s", code);
    snprintf(g->locations[idx].name, NAME_LEN, "%s", name);
    snprintf(g->locations[idx].category, CAT_LEN, "%s", category);
    g->numLocations++;
    return idx;
}

int isValidLocation(const CampusGraph *g, int id) {
    return id >= 0 && id < g->numLocations;
}

int getLocationDegree(const CampusGraph *g, int id) {
    if (!isValidLocation(g, id)) {
        return 0;
    }
    int deg = 0;
    for (int j = 0; j < g->numLocations; j++) {
        if (g->adjMatrix[id][j] == 1) {
            deg++;
        }
    }
    return deg;
}

/* Adds an undirected campus path between location u and location v */
int addPath(CampusGraph *g, int u, int v, int verbose) {
    if (!isValidLocation(g, u) || !isValidLocation(g, v)) {
        if (verbose) {
            printf("Error: Invalid location ID. Choose between 0 and %d.\n",
                   g->numLocations - 1);
        }
        return 0;
    }
    if (u == v) {
        if (verbose) {
            printf("Error: Self-loop path (%d -> %d) is not allowed.\n", u, v);
        }
        return 0;
    }
    if (g->adjMatrix[u][v] == 1) {
        if (verbose) {
            printf("Notice: Path between %s and %s already exists.\n",
                   g->locations[u].name, g->locations[v].name);
        }
        return 0;
    }

    g->adjMatrix[u][v] = 1;
    g->adjMatrix[v][u] = 1;
    g->numEdges++;
    if (verbose) {
        printf("Path added successfully: %s (%s) <-> %s (%s)\n",
               g->locations[u].name, g->locations[u].code,
               g->locations[v].name, g->locations[v].code);
    }
    return 1;
}

/* Removes an existing undirected path between location u and location v */
int removePath(CampusGraph *g, int u, int v) {
    if (!isValidLocation(g, u) || !isValidLocation(g, v)) {
        printf("Error: Invalid location ID. Choose between 0 and %d.\n",
               g->numLocations - 1);
        return 0;
    }
    if (u == v || g->adjMatrix[u][v] == 0) {
        printf("Error: No direct path exists between %s and %s.\n",
               g->locations[u].name, g->locations[v].name);
        return 0;
    }

    g->adjMatrix[u][v] = 0;
    g->adjMatrix[v][u] = 0;
    g->numEdges--;
    printf("Path removed successfully: %s <-> %s\n",
           g->locations[u].name, g->locations[v].name);
    return 1;
}

void loadDefaultCampusMap(CampusGraph *g) {
    initGraph(g);

    addLocation(g, "MG", "Main Gate", "Entry Point");
    addLocation(g, "AD", "Admin Block", "Administration");
    addLocation(g, "UI", "UIT Block", "Academic");
    addLocation(g, "LB", "Central Library", "Academic");
    addLocation(g, "AU", "Auditorium", "Event Hall");
    addLocation(g, "FC", "Food Court", "Facility");
    addLocation(g, "SG", "Sports Ground", "Recreation");
    addLocation(g, "HB", "Hostel Block", "Residential");

    /* 9 initial bidirectional campus pathways; Hostel Block (7) starts isolated */
    addPath(g, 0, 1, 0); /* Main Gate <-> Admin Block */
    addPath(g, 0, 2, 0); /* Main Gate <-> UIT Block */
    addPath(g, 1, 3, 0); /* Admin Block <-> Central Library */
    addPath(g, 1, 4, 0); /* Admin Block <-> Auditorium */
    addPath(g, 2, 3, 0); /* UIT Block <-> Central Library */
    addPath(g, 2, 5, 0); /* UIT Block <-> Food Court */
    addPath(g, 3, 4, 0); /* Central Library <-> Auditorium */
    addPath(g, 4, 6, 0); /* Auditorium <-> Sports Ground */
    addPath(g, 5, 6, 0); /* Food Court <-> Sports Ground */
}

/* ---------------- Display Functions ---------------- */

void displayAllLocations(const CampusGraph *g) {
    printf("\n--------------------------------------------------------------------------\n");
    printf("%-4s %-6s %-20s %-18s %-12s\n",
           "ID", "Code", "Location Name", "Category", "Direct Paths");
    printf("--------------------------------------------------------------------------\n");
    for (int i = 0; i < g->numLocations; i++) {
        printf("%-4d %-6s %-20s %-18s %-12d\n",
               g->locations[i].id,
               g->locations[i].code,
               g->locations[i].name,
               g->locations[i].category,
               getLocationDegree(g, i));
    }
    printf("--------------------------------------------------------------------------\n");
    printf("Total Locations: %d | Active Bidirectional Paths: %d\n",
           g->numLocations, g->numEdges);
}

void displayAdjacencyMatrix(const CampusGraph *g) {
    printf("\n--- Campus Adjacency Matrix (1 = Direct Path, 0 = No Direct Path) ---\n\n");
    printf("       ");
    for (int j = 0; j < g->numLocations; j++) {
        printf("%-4s", g->locations[j].code);
    }
    printf("\n       ");
    for (int j = 0; j < g->numLocations; j++) {
        printf("----");
    }
    printf("\n");

    for (int i = 0; i < g->numLocations; i++) {
        printf("%d %-4s|", i, g->locations[i].code);
        for (int j = 0; j < g->numLocations; j++) {
            printf(" %-3d", g->adjMatrix[i][j]);
        }
        printf("  (%s)\n", g->locations[i].name);
    }

    printf("\nDirect Neighbors Summary:\n");
    for (int i = 0; i < g->numLocations; i++) {
        int count = 0;
        printf(" [%d] %-16s -> ", i, g->locations[i].name);
        for (int j = 0; j < g->numLocations; j++) {
            if (g->adjMatrix[i][j] == 1) {
                if (count > 0) {
                    printf(", ");
                }
                printf("%s(%d)", g->locations[j].code, j);
                count++;
            }
        }
        if (count == 0) {
            printf("No direct connections (Isolated)");
        }
        printf("\n");
    }
}

/* ---------------- BFS Traversal & Reachability ---------------- */

void performBFS(const CampusGraph *g, int startId) {
    if (!isValidLocation(g, startId)) {
        printf("Error: Invalid starting location ID.\n");
        return;
    }

    int visited[MAX_LOCATIONS] = {0};
    int distance[MAX_LOCATIONS];
    int traversalOrder[MAX_LOCATIONS];
    int orderCount = 0;
    Queue q;

    for (int i = 0; i < g->numLocations; i++) {
        distance[i] = -1;
    }

    initQueue(&q);
    visited[startId] = 1;
    distance[startId] = 0;
    enqueue(&q, startId);

    while (!isQueueEmpty(&q)) {
        int current = dequeue(&q);
        traversalOrder[orderCount++] = current;

        for (int next = 0; next < g->numLocations; next++) {
            if (g->adjMatrix[current][next] == 1 && !visited[next]) {
                visited[next] = 1;
                distance[next] = distance[current] + 1;
                enqueue(&q, next);
            }
        }
    }

    printf("\n========================================================\n");
    printf("         BFS TRAVERSAL FROM: %s (%s)\n",
           g->locations[startId].name, g->locations[startId].code);
    printf("========================================================\n");
    printf("Visit Order : ");
    for (int i = 0; i < orderCount; i++) {
        int id = traversalOrder[i];
        printf("%s(%d)", g->locations[id].name, id);
        if (i < orderCount - 1) {
            printf(" -> ");
        }
    }
    printf("\n\nReachability Breakdown:\n");
    printf(" %-4s %-18s %-10s %-12s\n", "ID", "Location", "Hops", "Status");
    printf(" ------------------------------------------------\n");
    for (int i = 0; i < g->numLocations; i++) {
        if (visited[i]) {
            printf(" %-4d %-18s %-10d REACHABLE\n",
                   i, g->locations[i].name, distance[i]);
        } else {
            printf(" %-4d %-18s %-10s UNREACHABLE\n",
                   i, g->locations[i].name, "-");
        }
    }
    printf("--------------------------------------------------------\n");
    printf("Reachable Locations: %d / %d\n", orderCount, g->numLocations);

    char summary[64];
    snprintf(summary, sizeof(summary), "Visited %d/%d locations", orderCount, g->numLocations);
    saveQueryToFile("BFS_TRAVERSAL", g->locations[startId].name, "ALL", summary);
}

void checkReachability(const CampusGraph *g, int srcId, int destId) {
    if (!isValidLocation(g, srcId) || !isValidLocation(g, destId)) {
        printf("Error: Invalid source or destination location ID.\n");
        return;
    }

    int visited[MAX_LOCATIONS] = {0};
    int parent[MAX_LOCATIONS];
    int distance[MAX_LOCATIONS];
    Queue q;

    for (int i = 0; i < g->numLocations; i++) {
        parent[i] = -1;
        distance[i] = -1;
    }

    initQueue(&q);
    visited[srcId] = 1;
    distance[srcId] = 0;
    enqueue(&q, srcId);

    while (!isQueueEmpty(&q)) {
        int current = dequeue(&q);
        if (current == destId) {
            break;
        }
        for (int next = 0; next < g->numLocations; next++) {
            if (g->adjMatrix[current][next] == 1 && !visited[next]) {
                visited[next] = 1;
                parent[next] = current;
                distance[next] = distance[current] + 1;
                enqueue(&q, next);
            }
        }
    }

    printf("\n========================================================\n");
    printf("            DESTINATION REACHABILITY REPORT             \n");
    printf("========================================================\n");
    printf(" Origin      : %s (%s)\n", g->locations[srcId].name, g->locations[srcId].code);
    printf(" Destination : %s (%s)\n", g->locations[destId].name, g->locations[destId].code);

    if (!visited[destId]) {
        printf(" Status      : NOT REACHABLE\n");
        printf(" Reason      : No connected path exists in current map.\n");
        printf("========================================================\n");
        saveQueryToFile("REACHABILITY", g->locations[srcId].name,
                        g->locations[destId].name, "NOT REACHABLE");
        return;
    }

    /* Reconstruct shortest hop path using parent[] array */
    int path[MAX_LOCATIONS];
    int pathLen = 0;
    for (int v = destId; v != -1; v = parent[v]) {
        path[pathLen++] = v;
    }

    printf(" Status      : REACHABLE\n");
    printf(" Shortest Hop: %d hop(s)\n", distance[destId]);
    printf(" Route Path  : ");
    for (int i = pathLen - 1; i >= 0; i--) {
        printf("%s", g->locations[path[i]].name);
        if (i > 0) {
            printf(" -> ");
        }
    }
    printf("\n========================================================\n");

    char summary[64];
    snprintf(summary, sizeof(summary), "REACHABLE (%d hops)", distance[destId]);
    saveQueryToFile("REACHABILITY", g->locations[srcId].name,
                    g->locations[destId].name, summary);
}

/* ---------------- Menu & Main Entry ---------------- */

static void printMenu(void) {
    printf("\n------------------ MAIN MENU ------------------\n");
    printf(" 1. View All Campus Locations\n");
    printf(" 2. Add Path Between Two Locations\n");
    printf(" 3. Remove / Block a Path\n");
    printf(" 4. Display Campus Graph (Adjacency Matrix)\n");
    printf(" 5. Perform BFS Traversal from a Location\n");
    printf(" 6. Check Destination Reachability & Route\n");
    printf(" 7. Exit\n");
    printf("-----------------------------------------------\n");
}

int main(void) {
    CampusGraph campus;
    loadDefaultCampusMap(&campus);
    int choice = 0;

    printf("====================================================\n");
    printf("          CAMPUS ROUTE EXPLORER SYSTEM              \n");
    printf("   Uttaranchal Institute of Technology (Batch-8)    \n");
    printf("====================================================\n");

    while (choice != 7) {
        printMenu();
        if (!readInt("Enter your choice (1-7): ", &choice)) {
            printf("Invalid input! Please enter numeric values where required.\n");
            choice = 0;
            continue;
        }

        switch (choice) {
            case 1:
                displayAllLocations(&campus);
                break;

            case 2: {
                int u, v;
                displayAllLocations(&campus);
                if (!readInt("Enter First Location ID: ", &u) ||
                    !readInt("Enter Second Location ID: ", &v)) {
                    printf("Invalid input! Please enter numeric location IDs.\n");
                    break;
                }
                addPath(&campus, u, v, 1);
                break;
            }

            case 3: {
                int u, v;
                displayAllLocations(&campus);
                if (!readInt("Enter First Location ID to Unlink: ", &u) ||
                    !readInt("Enter Second Location ID to Unlink: ", &v)) {
                    printf("Invalid input! Please enter numeric location IDs.\n");
                    break;
                }
                removePath(&campus, u, v);
                break;
            }

            case 4:
                displayAdjacencyMatrix(&campus);
                break;

            case 5: {
                int startId;
                displayAllLocations(&campus);
                if (!readInt("Enter Starting Location ID for BFS: ", &startId)) {
                    printf("Invalid input! Please enter a numeric location ID.\n");
                    break;
                }
                performBFS(&campus, startId);
                break;
            }

            case 6: {
                int srcId, destId;
                displayAllLocations(&campus);
                if (!readInt("Enter Origin Location ID: ", &srcId) ||
                    !readInt("Enter Destination Location ID: ", &destId)) {
                    printf("Invalid input! Please enter numeric location IDs.\n");
                    break;
                }
                checkReachability(&campus, srcId, destId);
                break;
            }

            case 7:
                printf("\nThank you for using Campus Route Explorer. Have a great day!\n");
                break;

            default:
                printf("Invalid option! Please enter a number between 1 and 7.\n");
                break;
        }
    }

    return 0;
}
