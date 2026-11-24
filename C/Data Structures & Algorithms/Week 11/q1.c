#include <stdio.h>
#include <stdlib.h>

#define NUM_NODES 6

// ================= DYNAMIC QUEUE (For BFS) =================

typedef struct QueueNode {
    int vertex;
    struct QueueNode* next;
} QueueNode;

typedef struct Queue {
    QueueNode* front;
    QueueNode* rear;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    if (!q) {
        printf("Bellek tahsisi basarisiz!\n");
        exit(1);
    }
    q->front = q->rear = NULL;
    return q;
}

void enqueue(Queue* q, int vertex) {
    QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
    if (!newNode) {
        printf("Bellek tahsisi basarisiz!\n");
        exit(1);
    }
    newNode->vertex = vertex;
    newNode->next = NULL;

    if (q->rear == NULL) {
        q->front = q->rear = newNode;
        return;
    }
    q->rear->next = newNode;
    q->rear = newNode;
}

int dequeue(Queue* q) {
    if (q->front == NULL) return -1;
    QueueNode* temp = q->front;
    int vertex = temp->vertex;
    q->front = q->front->next;
    if (q->front == NULL) q->rear = NULL;
    free(temp);
    return vertex;
}

int isQueueEmpty(Queue* q) {
    return q->front == NULL;
}

void freeQueue(Queue* q) {
    while (!isQueueEmpty(q)) {
        dequeue(q);
    }
    free(q);
}

// ================= ADJACENCY MATRIX OPERATIONS =================

// Gorev 1: n x n boyutunda dinamik Komsuluk Matrisi olusturma
int** createAdjMatrix(int n) {
    int** matrix = (int**)malloc(n * sizeof(int*));
    if (!matrix) {
        printf("Bellek tahsisi basarisiz!\n");
        exit(1);
    }
    for (int i = 0; i < n; i++) {
        matrix[i] = (int*)calloc(n, sizeof(int));
        if (!matrix[i]) {
            printf("Bellek tahsisi basarisiz!\n");
            exit(1);
        }
    }
    return matrix;
}

// Yonsuz graf icin kenar ekleme (1-tabanli dugum numaralarini 0-tabanli indekse cevirir)
void addEdge(int** matrix, int u, int v) {
    int idxU = u - 1;
    int idxV = v - 1;
    if (idxU >= 0 && idxU < NUM_NODES && idxV >= 0 && idxV < NUM_NODES) {
        matrix[idxU][idxV] = 1;
        matrix[idxV][idxU] = 1;
    }
}

void printAdjMatrix(int** matrix, int n) {
    printf("=== Komsuluk Matrisi (%dx%d) ===\n    ", n, n);
    for (int j = 0; j < n; j++) {
        printf("%d ", j + 1);
    }
    printf("\n   ");
    for (int j = 0; j < n; j++) {
        printf("--");
    }
    printf("\n");

    for (int i = 0; i < n; i++) {
        printf("%d | ", i + 1);
        for (int j = 0; j < n; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void freeAdjMatrix(int** matrix, int n) {
    for (int i = 0; i < n; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

// ================= DEGREE CALCULATION =================

// Gorev 2: Her dugumun derecesini ve grafin genel derecesini hesaplama
void calculateDegrees(int** matrix, int n) {
    int totalDegree = 0;
    printf("=== Dugum Dereceleri ===\n");
    for (int i = 0; i < n; i++) {
        int degree = 0;
        for (int j = 0; j < n; j++) {
            if (matrix[i][j] == 1) {
                degree++;
            }
        }
        totalDegree += degree;
        printf("Dugum %d Derecesi: %d\n", i + 1, degree);
    }
    printf("Grafin Genel (Toplam) Derecesi: %d (Kenar Sayisi |E| = %d)\n\n",
           totalDegree, totalDegree / 2);
}

// ================= BIPARTITE CHECK (BFS 2-COLORING / PARITY) =================

// Gorev 3: Baslangic dugumunden uzaklik/renk (tek-cift) yontemiyle Bipartite kontrolu
void checkBipartite(int** matrix, int n, int startNode) {
    int* distance = (int*)malloc(n * sizeof(int));
    if (!distance) {
        printf("Bellek tahsisi basarisiz!\n");
        exit(1);
    }
    for (int i = 0; i < n; i++) {
        distance[i] = -1; // -1: Henuz ziyaret edilmedi
    }

    int startIdx = startNode - 1;
    distance[startIdx] = 0; // Baslangic dugumu: Uzaklik 0 (Mavi / Cift)

    Queue* q = createQueue();
    enqueue(q, startIdx);

    int isBipartite = 1;
    int conflictU = -1, conflictV = -1;

    while (!isQueueEmpty(q) && isBipartite) {
        int curr = dequeue(q);

        for (int next = 0; next < n; next++) {
            if (matrix[curr][next] == 1) {
                if (distance[next] == -1) {
                    distance[next] = distance[curr] + 1;
                    enqueue(q, next);
                } else if ((distance[next] % 2) == (distance[curr] % 2)) {
                    // Komsu dugumler ayni pariteye (tek-tek veya cift-cift) / renge sahip
                    isBipartite = 0;
                    conflictU = curr + 1;
                    conflictV = next + 1;
                    break;
                }
            }
        }
    }

    printf("=== Bipartite (Iki Parcali) Kontrolu (Baslangic: Dugum %d) ===\n", startNode);
    for (int i = 0; i < n; i++) {
        if (distance[i] != -1) {
            int color = distance[i] % 2;
            printf("Dugum %d -> Uzaklik: %d | Renk/Parite: %d (%s - %s)\n",
                   i + 1,
                   distance[i],
                   color,
                   color == 0 ? "Mavi" : "Kirmizi",
                   color == 0 ? "Cift" : "Tek");
        }
    }
    printf("\n");

    if (isBipartite) {
        printf("SONUC: Graf Iki Parcalidir (BIPARTITE).\n");
        printf("Kume U (Mavi / 0 - Istemciler): { ");
        for (int i = 0; i < n; i++) {
            if (distance[i] % 2 == 0) printf("%d ", i + 1);
        }
        printf("}\n");

        printf("Kume V (Kirmizi / 1 - Sunucular): { ");
        for (int i = 0; i < n; i++) {
            if (distance[i] % 2 == 1) printf("%d ", i + 1);
        }
        printf("}\n\n");
    } else {
        printf("CAKISMA: Komsu olan Dugum %d ve Dugum %d ayni renge/pariteye sahip!\n",
               conflictU, conflictV);
        printf("SONUC: Graf Iki Parcali (BIPARTITE) DEGILDIR.\n\n");
    }

    freeQueue(q);
    free(distance);
}

// ================= MAIN =================

int main() {
    int** adjMatrix = createAdjMatrix(NUM_NODES);

    // Baslangic kenar kumesi: E = {(1, 2), (1, 4), (2, 3), (3, 4), (3, 6), (4, 5), (5, 6)}
    int edges[][2] = {
        {1, 2}, {1, 4}, {2, 3}, {3, 4}, {3, 6}, {4, 5}, {5, 6}
    };
    int numEdges = sizeof(edges) / sizeof(edges[0]);

    for (int i = 0; i < numEdges; i++) {
        addEdge(adjMatrix, edges[i][0], edges[i][1]);
    }

    printf("**************************************************\n");
    printf("   ASAMA 1: MEVCUT AG TOPOLOJISI (7 KENAR)\n");
    printf("**************************************************\n\n");
    printAdjMatrix(adjMatrix, NUM_NODES);
    calculateDegrees(adjMatrix, NUM_NODES);
    checkBipartite(adjMatrix, NUM_NODES, 1);

    // Gorev 4: Dinamik Test — (2, 4) kenarinin eklenmesi
    printf("**************************************************\n");
    printf("   ASAMA 2: DINAMIK TEST - (2, 4) KENARI EKLENDI\n");
    printf("**************************************************\n\n");
    addEdge(adjMatrix, 2, 4);

    printAdjMatrix(adjMatrix, NUM_NODES);
    calculateDegrees(adjMatrix, NUM_NODES);
    checkBipartite(adjMatrix, NUM_NODES, 1);

    freeAdjMatrix(adjMatrix, NUM_NODES);
    return 0;
}