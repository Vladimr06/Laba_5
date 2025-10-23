#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

void generate_incidence_matrix(int matrix[][100], int size) {
    srand(time(NULL));

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            matrix[i][j] = 0;
        }
    }

    int edge_count = 0;

    for (int i = 0; i < size && edge_count < size; i++) {
        if (rand() % 100 < 20) {
            matrix[i][i] = 2;
            edge_count++;
        }
    }

    for (int i = 0; i < size && edge_count < size; i++) {
        for (int j = i + 1; j < size && edge_count < size; j++) {
            if (rand() % 2 == 1) {
                matrix[i][j] = 1;
                matrix[j][i] = 1;
                edge_count++;
            }
        }
    }

    if (edge_count == 0) {
        matrix[0][0] = 1;
        if (size > 1) {
            matrix[1][0] = 1;
        }
    }
}

void print_incidence_matrix(int matrix[][100], int size) {
    printf("1. Матрица инцидентности графа G:\n\n");

    printf("   ");
    for (int j = 0; j < size; j++) {
        printf(" %c ", 'a' + j);
    }
    printf("\n");

    for (int i = 0; i < size; i++) {
        printf("%2d|", i + 1);
        for (int j = 0; j < size; j++) {
            printf("%2d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int count_edges(int matrix[][100], int size) {
    int edge_count = 0;
    for (int i = 0; i < size; i++) {
        for (int j = i; j < size; j++) {
            if (matrix[i][j]) {
                edge_count++;
            }
        }
    }
    return edge_count;
}

void analyze_graph_by_incidence(int matrix[][100], int size) {
    printf("\n2. Анализ графа:\n");

    int vertex_count = size;
    int edge_count = count_edges(matrix, size);
    int loop_count = 0;
    int regular_edge_count = 0;

    for (int i = 0; i < size; i++) {
        for (int j = i; j < size; j++) {
            if (matrix[i][j] == 2) {
                loop_count++;
            }
            else if (matrix[i][j] == 1) {
                regular_edge_count++;
            }
        }
    }

    printf("Количество вершин: %d\n", vertex_count);
    printf("Количество ребер: %d\n", edge_count);
    printf("Петли: %d\n", loop_count);
    printf("Обычные ребра: %d\n", regular_edge_count / 2);
}

void calculate_degrees(int matrix[][100], int size) {
    printf("\nСтепени вершин (с учетом петель):\n");
    for (int i = 0; i < size; i++) {
        int degree = 0;
        for (int j = 0; j < size; j++) {
            if (matrix[i][j] == 1) {
                degree++;
            }
            else if (matrix[i][j] == 2) {
                degree += 2;
            }
        }
        printf("Вершина %d: степень %d\n", i + 1, degree);
    }
}

void find_special_vertices(int matrix[][100], int size) {
    printf("\n3. Поиск специальных вершин:\n");

    int isolated[100] = { 0 };
    int pendant[100] = { 0 };
    int dominant[100] = { 0 };
    int isolated_count = 0;
    int pendant_count = 0;
    int dominant_count = 0;

    for (int i = 0; i < size; i++) {
        int degree = 0;
        int has_loop = 0;

        for (int j = 0; j < size; j++) {
            if (matrix[i][j] == 1) {
                degree++;
            }
            else if (matrix[i][j] == 2) {
                degree += 2;
                has_loop = 1;
            }
        }

        if ((degree == 0 && !has_loop)) {
            isolated[isolated_count++] = i + 1;
        }
        else if (degree == 1 && !has_loop) {
            pendant[pendant_count++] = i + 1;
        }

        int connected_to_all = 1;
        for (int k = 0; k < size; k++) {
            if (k != i && (!matrix[i][k])) {
                connected_to_all = 0;
                break;
            }
        }
        if (connected_to_all) {
            dominant[dominant_count++] = i + 1;
        }
    }

    printf("Изолированные вершины (степень 0): ");
    if (isolated_count > 0) {
        for (int i = 0; i < isolated_count; i++) {
            printf("%d ", isolated[i]);
        }
    }
    else {
        printf("отсутствуют");
    }
    printf("\n");

    printf("Концевые вершины (степень 1): ");
    if (pendant_count > 0) {
        for (int i = 0; i < pendant_count; i++) {
            printf("%d ", pendant[i]);
        }
    }
    else {
        printf("отсутствуют");
    }
    printf("\n");

    printf("Доминирующие вершины (связаны со всеми остальными): ");
    if (dominant_count > 0) {
        for (int i = 0; i < dominant_count; i++) {
            printf("%d ", dominant[i]);
        }
    }
    else {
        printf("отсутствуют");
    }
    printf("\n");
}

int main() {
    setlocale(LC_ALL, "Russian");

    int size;
    int incidence_matrix[100][100];

    printf("Введите количество вершин графа: ");
    while (1) {
        if (scanf("%d", &size) == 1) {
            if (size > 0 && size <= 100) {
                break;
            }
            else {
                printf("Ошибка: введите число от 1 до 100: ");
            }
        }
        else {
            printf("Ошибка: введите целое число: ");
            while (getchar() != '\n');
        }
    }

    generate_incidence_matrix(incidence_matrix, size);

    print_incidence_matrix(incidence_matrix, size);

    analyze_graph_by_incidence(incidence_matrix, size);

    calculate_degrees(incidence_matrix, size);

    find_special_vertices(incidence_matrix, size);

    return 0;
}
