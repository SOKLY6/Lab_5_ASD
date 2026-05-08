#include <stdio.h>
#include <stdlib.h>

#include "menu.h"
#include "io.h"
#include "graph_utils.h"
#include "errors.h"

int main(void) {
    int v_count = 0;
    int **matrix = NULL;
    int choice;
    char buffer[100];

    printf("Введите количество вершин графа: ");
    if (input_dimensions(&v_count) != 0) {
        printf("Ошибка: некорректный ввод.\n");
        return INCORRECT_DATA_FORMAT;
    }
    v_count++;

    if (init_matrix(&matrix, v_count) != 0) {
        printf("Ошибка памяти!\n");
        return ALLOCATION_MEMORY_ERROR;
    }

    while (1) {
        menu();

        /* Читаем всю строку ввода */
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) break;

        /* Проверяем: если считалось число, а после него НЕ конец строки — это ошибка */
        char extra;
        if (sscanf(buffer, "%d%c", &choice, &extra) != 2 || extra != '\n') {
            printf("Ошибка: введите только одну цифру!\n");
            continue;
        }

        if (choice == 5) break;

        switch (choice) {
            case 1: {
                int v1, v2, w;
                printf("Введите ребро (откуда куда вес): ");
                if (input_edge(&v1, &v2, &w, &v_count) == 0) {
                    matrix[v1][v2] = w;
                    printf("Ребро добавлено.\n");
                } else {
                    printf("Ошибка ввода!\n");
                }
                break;
            }
            case 2: {
                int v1, v2;
                printf("Введите вершины для удаления (откуда куда): ");
                if (scanf("%d %d", &v1, &v2) == 2) {
                    if (v1 >= 1 && v1 <= v_count && v2 >= 1 && v2 <= v_count) {
                        if (matrix[v1 - 1][v2 - 1] != 0) {
                            matrix[v1 - 1][v2 - 1] = 0;
                            printf("Ребро удалено.\n");
                        } else {
                            printf("Ошибка: такого ребра не существует.\n");
                        }
                    } else {
                        printf("Ошибка: вершины вне диапазона.\n");
                    }
                }
                while (getchar() != '\n'); 
                break;
            }
            case 3:
                printf("\nМатрица смежности:\n");
                output_matrix(matrix, v_count, v_count);
                printf("\n");
                break;
            case 4: {
                int res = 0;
                int *visited = (int*)calloc(v_count, sizeof(int));
                
                for (int i = 0; i < v_count; i++) {
                    if (visited[i] == 0 && res == 0) {
                        is_acyclic(matrix, i, v_count, visited, &res);
                    }
                }

                if (res == 1) {
                    printf("\nОшибка: найден цикл!\n");
                } else {
                    for (int i = 0; i < v_count; i++) {
                        visited[i] = 0;
                    }

                    int *order_arr = (int*)malloc(v_count * sizeof(int));
                    int *current_pos = order_arr;

                    for (int i = 0; i < v_count; i++) {
                        if (visited[i] == 0) {
                            topological_sorting(matrix, i, v_count, visited, &current_pos);
                        }
                    }

                    printf("\nРезультат сортировки: ");
                    for (int i = v_count - 1; i >= 0; i--) {
                        printf("%d ", order_arr[i] + 1);
                    }
                    printf("\n");
                    free(order_arr);
                }
                free(visited);
                break;
            }
            default:
                printf("Неверный выбор.\n");
        }
    }

    destroy_matrix(matrix, v_count);
    return 0;
}