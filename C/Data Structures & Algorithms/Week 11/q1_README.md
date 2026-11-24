# Soru 1: Komşuluk Matrisi, Derece Hesabı ve Bipartite Kontrolü

## Senaryo ve Problem Tanımı

Bir ağ yöneticisi, sunucular ve istemciler arasındaki bağlantıları iki farklı küme (**İstemciler $U$** ve **Sunucular $V$**) arasında organize etmek istemektedir. Güvenlik politikaları gereği aynı küme içindeki cihazların birbirine doğrudan bağlanması yasaktır (grafın **Bipartite / İki Parçalı** olması gerekir).

* **Düğüm Sayısı:** $n = 6$ ($1, 2, 3, 4, 5, 6$)
* **Başlangıç Kenar Kümesi:** $E = \{(1, 2), (1, 4), (2, 3), (3, 4), (3, 6), (4, 5), (5, 6)\}$

---

## Görev Çözümleri ve Analizler

### 1. Komşuluk Matrisi ($6 \times 6$)

Yönsüz graf için oluşturulan simetrik komşuluk matrisi:

| Düğüm | 1 | 2 | 3 | 4 | 5 | 6 |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **1** | 0 | 1 | 0 | 1 | 0 | 0 |
| **2** | 1 | 0 | 1 | 0 | 0 | 0 |
| **3** | 0 | 1 | 0 | 1 | 0 | 1 |
| **4** | 1 | 0 | 1 | 0 | 1 | 0 |
| **5** | 0 | 0 | 0 | 1 | 0 | 1 |
| **6** | 0 | 0 | 1 | 0 | 1 | 0 |

---

### 2. Derece Hesaplaması

Her bir satırdaki $1$'lerin toplamı ilgili düğümün derecesini ($\deg(v)$) verir:

* $\deg(1) = 2$
* $\deg(2) = 2$
* $\deg(3) = 3$
* $\deg(4) = 3$
* $\deg(5) = 2$
* $\deg(6) = 2$
* **Grafın Genel (Toplam) Derecesi:** $\sum_{v=1}^{6} \deg(v) = 14$ (El Sıkışma Teoremi gereği $2|E| = 2 \times 7 = 14$)

---

### 3. Bipartite Kontrolü (BFS Renklendirme / Tek-Çift Parite Yöntemi)

Başlangıç düğümü **1** seçilip uzaklığı $0$ (**Mavi / Çift**) atandığında BFS ile elde edilen uzaklık ve renk dağılımı:

* **Düğüm 1:** Uzaklık $= 0 \implies$ Renk: `0` (Mavi / Çift)
* **Düğüm 2:** Uzaklık $= 1 \implies$ Renk: `1` (Kırmızı / Tek)
* **Düğüm 4:** Uzaklık $= 1 \implies$ Renk: `1` (Kırmızı / Tek)
* **Düğüm 3:** Uzaklık $= 2 \implies$ Renk: `0` (Mavi / Çift)
* **Düğüm 5:** Uzaklık $= 2 \implies$ Renk: `0` (Mavi / Çift)
* **Düğüm 6:** Uzaklık $= 3 \implies$ Renk: `1` (Kırmızı / Tek)

**Sonuç:** Hiçbir komşu düğüm çifti aynı renge/pariteye sahip değildir. Graf **İki Parçalıdır (BIPARTITE)**:
* **Küme $U$ (Mavi / İstemciler):** $\{1, 3, 5\}$
* **Küme $V$ (Kırmızı / Sunucular):** $\{2, 4, 6\}$

---

### 4. Dinamik Test: $(2, 4)$ Kenarının Eklenmesi

Kenar listesine $(2, 4)$ bağlantısı eklendiğinde gözlemlenen değişimler ve nedenleri:

1. **Derece Değişimi:**
   * $\deg(2)$ değeri $2 \to 3$ olur.
   * $\deg(4)$ değeri $3 \to 4$ olur.
   * Grafın genel derecesi $14 \to 16$ yükselir ($|E| = 8$).
2. **Bipartite Özelliğinin Bozulması:**
   * Başlangıç grafında Düğüm 2 ve Düğüm 4'ün her ikisi de Düğüm 1'e $1$ adım uzaklıkta olduğu için **Kırmızı (Tek / Parite 1)** etiketine sahiptir ve aynı kümede ($V$ - Sunucular) yer alır.
   * $(2, 4)$ kenarı eklendiğinde aynı pariteye (`Tek - Tek`) sahip iki komşu düğüm doğrudan birbirine bağlanır ve çakışma oluşur.
   * **Graf Teorisi Nedeni:** Bu bağlantı grafta $1 - 2 - 4 - 1$ şeklinde **3 uzunluğunda tek bir çevrim (odd cycle)** oluşturur. Bir grafın bipartite olabilmesinin gerek ve yeter şartı tek uzunlukta çevrim içermemesidir. Ayrıca güvenlik politikası gereği aynı kümedeki iki cihaz doğrudan bağlandığı için kural ihlali oluşur.

---

## C Uygulaması (`q1.c`)

```c
#include <stdio.h>
#include <stdlib.h>

#define NUM_NODES 6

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

void checkBipartite(int** matrix, int n, int startNode) {
    int* distance = (int*)malloc(n * sizeof(int));
    if (!distance) {
        printf("Bellek tahsisi basarisiz!\n");
        exit(1);
    }
    for (int i = 0; i < n; i++) {
        distance[i] = -1;
    }

    int startIdx = startNode - 1;
    distance[startIdx] = 0;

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

int main() {
    int** adjMatrix = createAdjMatrix(NUM_NODES);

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
```