#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <ctype.h>

#define NUM_NODES 6
#define INF (INT_MAX / 2)

// ================= WEIGHTED GRAPH OPERATIONS =================

int** createWeightedGraph(int n) {
    int** graph = (int**)malloc(n * sizeof(int*));
    if (!graph) {
        printf("Bellek tahsisi basarisiz!\n");
        exit(1);
    }
    for (int i = 0; i < n; i++) {
        graph[i] = (int*)malloc(n * sizeof(int));
        if (!graph[i]) {
            printf("Bellek tahsisi basarisiz!\n");
            exit(1);
        }
        for (int j = 0; j < n; j++) {
            graph[i][j] = (i == j) ? 0 : INF;
        }
    }
    return graph;
}

void addUndirectedEdge(int** graph, char uChar, char vChar, int weight) {
    int u = toupper(uChar) - 'A';
    int v = toupper(vChar) - 'A';
    if (u >= 0 && u < NUM_NODES && v >= 0 && v < NUM_NODES) {
        graph[u][v] = weight;
        graph[v][u] = weight;
    }
}

void freeGraph(int** graph, int n) {
    for (int i = 0; i < n; i++) {
        free(graph[i]);
    }
    free(graph);
}

// ================= DIJKSTRA ALGORITHM & STEP TABLE =================

void printStepTable(int step, int selectedNode, int* known, int* distance, int* path, int n) {
    if (step == 0) {
        printf("--- Adim 0 (Baslangic Durumu) ---\n");
    } else {
        printf("--- Adim %d (Secilen Dugum: %c) ---\n", step, 'A' + selectedNode);
    }

    printf("%-8s | %-15s | %-18s | %-10s\n", "Dugum", "Isaret (Known)", "Maliyet (Distance)", "Yol (Path)");
    printf("-------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        char distStr[16];
        if (distance[i] >= INF) {
            snprintf(distStr, sizeof(distStr), "INF");
        } else {
            snprintf(distStr, sizeof(distStr), "%d", distance[i]);
        }

        char pathChar = (path[i] == -1) ? '-' : ('A' + path[i]);
        printf("%-8c | %-15d | %-18s | %-10c\n", 'A' + i, known[i], distStr, pathChar);
    }
    printf("\n");
}

int getMinDistanceVertex(int* distance, int* known, int n) {
    int minVal = INF;
    int minIdx = -1;

    for (int v = 0; v < n; v++) {
        if (!known[v] && distance[v] < minVal) {
            minVal = distance[v];
            minIdx = v;
        }
    }
    return minIdx;
}

// Gorev 1: Her adimda Known, Distance ve Path bilgilerini guncelleyen Dijkstra
void dijkstra(int** graph, int n, int startNode, int* distance, int* path, int printSteps) {
    int* known = (int*)calloc(n, sizeof(int));
    if (!known) {
        printf("Bellek tahsisi basarisiz!\n");
        exit(1);
    }

    for (int i = 0; i < n; i++) {
        distance[i] = INF;
        path[i] = -1;
    }
    distance[startNode] = 0;

    if (printSteps) {
        printStepTable(0, -1, known, distance, path, n);
    }

    for (int step = 1; step <= n; step++) {
        int u = getMinDistanceVertex(distance, known, n);
        if (u == -1) break;

        known[u] = 1;

        for (int v = 0; v < n; v++) {
            if (!known[v] && graph[u][v] != INF && distance[u] + graph[u][v] < distance[v]) {
                distance[v] = distance[u] + graph[u][v];
                path[v] = u;
            }
        }

        if (printSteps) {
            printStepTable(step, u, known, distance, path, n);
        }
    }

    free(known);
}

// ================= REVERSE ROUTE BACKTRACKING =================

// Gorev 2: Tersten okuma yontemiyle en dusuk maliyetli rotayi ve maliyeti yazdirma
void printRouteReverse(int startNode, int targetNode, int* distance, int* path) {
    printf("%c -> %c En Kisa Rota: ", 'A' + startNode, 'A' + targetNode);

    if (distance[targetNode] >= INF) {
        printf("Ulasilamiyor!\n");
        return;
    }

    int* reverseStack = (int*)malloc(NUM_NODES * sizeof(int));
    if (!reverseStack) {
        printf("Bellek tahsisi basarisiz!\n");
        exit(1);
    }

    int count = 0;
    int curr = targetNode;
    while (curr != -1) {
        reverseStack[count++] = curr;
        curr = path[curr];
    }

    for (int i = count - 1; i >= 0; i--) {
        printf("%c", 'A' + reverseStack[i]);
        if (i > 0) printf(" -> ");
    }
    printf(" | Toplam Maliyet: %d\n", distance[targetNode]);

    free(reverseStack);
}

// ================= CENTRALITY ANALYSIS =================

// Gorev 3: Tum dugumleri sirayla kok secerek en merkezi dugumu tespit etme
void findCentralNodes(int** graph, int n) {
    int* distance = (int*)malloc(n * sizeof(int));
    int* path = (int*)malloc(n * sizeof(int));
    int* totalCosts = (int*)malloc(n * sizeof(int));

    if (!distance || !path || !totalCosts) {
        printf("Bellek tahsisi basarisiz!\n");
        exit(1);
    }

    int minTotalCost = INF;

    printf("=============================================================\n");
    printf("   GOREV 3: MERKEZI DUGUM ANALIZI (TUM KOKLER A - F)\n");
    printf("=============================================================\n");

    for (int root = 0; root < n; root++) {
        dijkstra(graph, n, root, distance, path, 0);

        int sumCost = 0;
        for (int target = 0; target < n; target++) {
            if (distance[target] < INF) {
                sumCost += distance[target];
            }
        }
        totalCosts[root] = sumCost;

        if (sumCost < minTotalCost) {
            minTotalCost = sumCost;
        }

        printf("Kok Dugum %c -> En Kisa Yol Agaci Toplam Maliyeti: %d\n", 'A' + root, sumCost);
    }

    printf("\nSONUC: En dusuk toplam maliyete (%d) sahip en merkezi dugum(ler): ", minTotalCost);
    int first = 1;
    for (int i = 0; i < n; i++) {
        if (totalCosts[i] == minTotalCost) {
            if (!first) printf(", ");
            printf("%c", 'A' + i);
            first = 0;
        }
    }
    printf("\n\n");

    free(distance);
    free(path);
    free(totalCosts);
}

// ================= MAIN =================

int main() {
    int** graph = createWeightedGraph(NUM_NODES);

    // Girdi tablosundaki yonsuz ve agirlikli kenarlar
    addUndirectedEdge(graph, 'A', 'B', 7);
    addUndirectedEdge(graph, 'A', 'C', 5);
    addUndirectedEdge(graph, 'A', 'F', 1);
    addUndirectedEdge(graph, 'B', 'C', 1);
    addUndirectedEdge(graph, 'B', 'D', 1);
    addUndirectedEdge(graph, 'B', 'E', 3);
    addUndirectedEdge(graph, 'C', 'D', 2);
    addUndirectedEdge(graph, 'C', 'E', 1);
    addUndirectedEdge(graph, 'D', 'F', 7);
    addUndirectedEdge(graph, 'E', 'F', 2);

    char rootChar;
    int rootNode = -1;

    while (rootNode < 0 || rootNode >= NUM_NODES) {
        printf("Dijkstra tablosu icin kok dugumu giriniz (A-F): ");
        if (scanf(" %c", &rootChar) != 1) {
            freeGraph(graph, NUM_NODES);
            return 1;
        }
        rootChar = toupper(rootChar);
        if (rootChar >= 'A' && rootChar <= 'F') {
            rootNode = rootChar - 'A';
        } else {
            printf("Gecersiz giris! Lutfen A ile F arasinda bir harf giriniz.\n");
        }
    }

    int* distance = (int*)malloc(NUM_NODES * sizeof(int));
    int* path = (int*)malloc(NUM_NODES * sizeof(int));
    if (!distance || !path) {
        printf("Bellek tahsisi basarisiz!\n");
        exit(1);
    }

    printf("\n=============================================================\n");
    printf("   GOREV 1: DIJKSTRA ADIM TABLOSU (KOK DUGUM: %c)\n", 'A' + rootNode);
    printf("=============================================================\n\n");
    dijkstra(graph, NUM_NODES, rootNode, distance, path, 1);

    printf("=============================================================\n");
    printf("   GOREV 2: ROTA CIKTISI (TERSTEN OKUMA YONTEMI)\n");
    printf("=============================================================\n");

    if (rootNode == 0) {
        // Kullanici A sectiginde dogrudan B ve D rotalarini yazdir
        printRouteReverse(0, 1, distance, path); // A -> B
        printRouteReverse(0, 3, distance, path); // A -> D
    } else {
        // Secilen kokten B ve D'ye rotalari yazdir, ardindan gorev geregi A -> B ve A -> D'yi de goster
        printRouteReverse(rootNode, 1, distance, path);
        printRouteReverse(rootNode, 3, distance, path);

        printf("\n[Gorev 2 Sabit Kontrol - Kok Dugum A Secildiginde]:\n");
        int* distA = (int*)malloc(NUM_NODES * sizeof(int));
        int* pathA = (int*)malloc(NUM_NODES * sizeof(int));
        dijkstra(graph, NUM_NODES, 0, distA, pathA, 0);
        printRouteReverse(0, 1, distA, pathA);
        printRouteReverse(0, 3, distA, pathA);
        free(distA);
        free(pathA);
    }
    printf("\n");

    // Gorev 3: Tum dugumler icin merkezi dugum tespiti
    findCentralNodes(graph, NUM_NODES);

    free(distance);
    free(path);
    freeGraph(graph, NUM_NODES);
    return 0;
}