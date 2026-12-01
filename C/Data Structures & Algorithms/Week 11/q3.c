#include <stdio.h>
#include <stdlib.h>

#define NUM_COURSES 6
#define NUM_STUDENTS 4
#define MAX_ENROLLED 6

typedef struct {
    int id;
    int courses[MAX_ENROLLED];
    int courseCount;
} Student;

typedef struct {
    int courseId;
    int degree;
} CourseDegree;

// n x n boyutunda dinamik Komsuluk Matrisi olusturur
int** createMatrix(int n) {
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

void freeMatrix(int** matrix, int n) {
    for (int i = 0; i < n; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

// Gorev 1: Ogrenci ders kayit listelerinden otomatik Cakisma Grafi (Komsuluk Matrisi) olusturur
int** buildConflictGraph(Student students[], int studentCount, int courseCount) {
    int** adjMatrix = createMatrix(courseCount);

    for (int s = 0; s < studentCount; s++) {
        for (int i = 0; i < students[s].courseCount; i++) {
            for (int j = i + 1; j < students[s].courseCount; j++) {
                int c1 = students[s].courses[i];
                int c2 = students[s].courses[j];
                if (c1 != c2) {
                    adjMatrix[c1][c2] = 1;
                    adjMatrix[c2][c1] = 1;
                }
            }
        }
    }
    return adjMatrix;
}

void printConflictMatrix(int** matrix, int n) {
    printf("=== Cakisma Grafi (Komsuluk Matrisi) ===\n     ");
    for (int j = 0; j < n; j++) {
        printf("d%-2d ", j);
    }
    printf("\n    ");
    for (int j = 0; j < n; j++) {
        printf("----");
    }
    printf("\n");

    for (int i = 0; i < n; i++) {
        printf("d%-2d| ", i);
        for (int j = 0; j < n; j++) {
            printf("%-3d ", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Gorev 2 & 3: Welch-Powell Renklendirme Algoritmasi ve Oturum Raporlama
void welchPowellSchedule(int** adjMatrix, int n) {
    CourseDegree* list = (CourseDegree*)malloc(n * sizeof(CourseDegree));
    int* color = (int*)calloc(n, sizeof(int)); // 0: Henuz boyanmadi
    if (!list || !color) {
        printf("Bellek tahsisi basarisiz!\n");
        exit(1);
    }

    // 1. Her dersin (dugumun) derecesini hesapla
    for (int i = 0; i < n; i++) {
        int deg = 0;
        for (int j = 0; j < n; j++) {
            if (adjMatrix[i][j] == 1) deg++;
        }
        list[i].courseId = i;
        list[i].degree = deg;
    }

    // 2. Dugumleri derecelerine gore buyukten kucuge sirala (esitlikte kucuk indeks once)
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (list[j].degree < list[j + 1].degree) {
                CourseDegree temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }

    printf("=== Derece Siralamasi (Buyukten Kucuge) ===\n");
    for (int i = 0; i < n; i++) {
        printf("d%d (Derece: %d)%s", list[i].courseId, list[i].degree, (i < n - 1) ? " -> " : "\n\n");
    }

    // 3. Welch-Powell Renklendirme
    int currentColor = 0;
    int coloredCount = 0;

    while (coloredCount < n) {
        currentColor++;
        for (int i = 0; i < n; i++) {
            int u = list[i].courseId;
            if (color[u] == 0) {
                // u dugumu, currentColor rengine sahip herhangi bir dugume komsu mu?
                int canColor = 1;
                for (int v = 0; v < n; v++) {
                    if (color[v] == currentColor && adjMatrix[u][v] == 1) {
                        canColor = 0;
                        break;
                    }
                }
                if (canColor) {
                    color[u] = currentColor;
                    coloredCount++;
                }
            }
        }
    }

    // 4. Raporlama: Kromatik Sayi ve Oturum Gruplari
    printf("=== Sinav Takvimi Raporu ===\n");
    printf("Gerekli Minimum Sinav Oturumu Sayisi (Kromatik Sayi): %d\n", currentColor);
    for (int c = 1; c <= currentColor; c++) {
        printf("Oturum %d: { ", c);
        int first = 1;
        for (int i = 0; i < n; i++) {
            if (color[i] == c) {
                if (!first) printf(", ");
                printf("d%d", i);
                first = 0;
            }
        }
        printf(" }\n");
    }
    printf("\n");

    free(list);
    free(color);
}

// Ogrencinin kayitli oldugu bir dersi siler (Dinamik Guncelleme Testi icin)
void dropCourse(Student* student, int courseId) {
    int foundIdx = -1;
    for (int i = 0; i < student->courseCount; i++) {
        if (student->courses[i] == courseId) {
            foundIdx = i;
            break;
        }
    }
    if (foundIdx != -1) {
        for (int i = foundIdx; i < student->courseCount - 1; i++) {
            student->courses[i] = student->courses[i + 1];
        }
        student->courseCount--;
    }
}

int main() {
    // Baslangic Ogrenci - Ders Kayit Listesi
    Student students[NUM_STUDENTS] = {
        {1, {0, 1, 4}, 3}, // Ogrenci-1: d0, d1, d4
        {2, {0, 2, 4}, 3}, // Ogrenci-2: d0, d2, d4
        {3, {2, 3, 5}, 3}, // Ogrenci-3: d2, d3, d5
        {4, {3, 4, 5}, 3}  // Ogrenci-4: d3, d4, d5
    };

    printf("**************************************************\n");
    printf("   ASAMA 1: MEVCUT KAYIT LISTESI SINAV TAKVIMI\n");
    printf("**************************************************\n\n");

    int** graph1 = buildConflictGraph(students, NUM_STUDENTS, NUM_COURSES);
    printConflictMatrix(graph1, NUM_COURSES);
    welchPowellSchedule(graph1, NUM_COURSES);
    freeMatrix(graph1, NUM_COURSES);

    // Gorev 4: Dinamik Guncelleme Testi (Ogrenci-4, d4 dersini birakir)
    printf("**************************************************\n");
    printf("   ASAMA 2: DINAMIK TEST (OGRENCI-4 d4'U BIRAKTI)\n");
    printf("**************************************************\n\n");

    dropCourse(&students[3], 4); // Ogrenci-4 (indeks 3) listesinden d4 (4) cikarildi

    int** graph2 = buildConflictGraph(students, NUM_STUDENTS, NUM_COURSES);
    printConflictMatrix(graph2, NUM_COURSES);
    welchPowellSchedule(graph2, NUM_COURSES);
    freeMatrix(graph2, NUM_COURSES);

    return 0;
}