                continue;
            }
            u = readInt("Первая вершина: ", 1, *n) - 1;
            v = readInt("Вторая вершина: ", 1, *n) - 1;
            if (u == v) {
                printf("Нужно выбрать две разные вершины.\n");
                continue;
            }
            if (choice == 2 && !graph[u][v]) {
                printf("Эти вершины не соединены ребром. Стягивать нечего.\n");
                continue;
            }
            identifyVertices(graph, n, u, v);
            printf("Операция выполнена. Новая матрица:");
            printSmallMatrix(graph, *n);
        } else if (choice == 3) {
            u = readInt("Номер расщепляемой вершины: ", 1, *n) - 1;
            splitVertex(graph, n, u);
            printSmallMatrix(graph, *n);
        } else if (choice == 4) {
            printSmallMatrix(graph, *n);
            makeListFromSmall(graph, *n);
        }
    } while (choice != 0);
}

int main(void) {
    int g1[MAX_VERTICES][MAX_VERTICES] = { 0 };
    int g2[MAX_VERTICES][MAX_VERTICES] = { 0 };
    int result[MAX_VERTICES][MAX_VERTICES] = { 0 };
    int n, originalN, choice, operation, resultN;

    srand((unsigned int)time(NULL));
    printf("ЛАБОРАТОРНАЯ РАБОТА №6\n");
    printf("Унарные и бинарные операции над графами\n\n");

    n = readInt("Введите число вершин каждого исходного графа (2-12): ", 2, MAX_VERTICES);
    originalN = n;
    generateGraph(g1, n);
    generateGraph(g2, n);

    do {
        printf("\n================ МЕНЮ ================\n");
        printf("1. Показать матрицы смежности G1 и G2\n");
        printf("2. Показать списки смежности G1 и G2 (задание 1*)\n");
        printf("3. Унарные операции над G1 (задание 2)\n");
        printf("4. Объединение графов G1 и G2\n");
        printf("5. Пересечение графов G1 и G2\n");
        printf("6. Кольцевая сумма графов G1 и G2\n");
        printf("7. Декартово произведение графов (задание 4*)\n");
        printf("8. Сгенерировать новые G1 и G2\n");
        printf("0. Выход\n");
        choice = readInt("Ваш выбор: ", 0, 8);

        switch (choice) {
        case 1:
            printf("\nМатрица G1:");
            printSmallMatrix(g1, n);
            printf("\nМатрица G2:");
            printSmallMatrix(g2, originalN);
            break;
        case 2:
            printf("\nG1:");
            makeListFromSmall(g1, n);
            printf("\nG2:");
            makeListFromSmall(g2, originalN);
            break;
        case 3:
            unaryMenu(g1, &n);
            break;
        case 4:
        case 5:
        case 6:
            if (n != originalN) {
                printf("Бинарные операции требуют одинакового числа вершин. После изменения G1 сгенерируйте новые G1 и G2 (пункт 8).\n");
                break;
            }
            operation = choice - 3;
            binaryOperation(g1, g2, result, n, operation);
            resultN = n;
            if (choice == 6) resultN = removeIsolatedVertices(result, n);
            if (choice == 4) printf("\nОбъединение G1 и G2:");
            else if (choice == 5) printf("\nПересечение G1 и G2:");
            else printf("\nКольцевая сумма G1 и G2 (симметрическая разность рёбер):");
            printSmallMatrix(result, resultN);
            printf("\nСписки смежности результата:");
            {
                int temp[MAX_PRODUCT][MAX_PRODUCT] = { 0 };
                int i, j;
                for (i = 0; i < resultN; i++)
                    for (j = 0; j < resultN; j++) temp[i][j] = result[i][j];
                printAdjacencyList(temp, resultN);
            }
            break;
        case 7:
            if (n != originalN) {
                printf("Для декартова произведения восстановите одинаковый размер исходных графов через пункт 8.\n");
                break;
            }
            cartesianProduct(g1, g2, n, originalN);
            break;
        case 8:
            n = readInt("Введите новое число вершин (2-12): ", 2, MAX_VERTICES);
            originalN = n;
            generateGraph(g1, n);
            generateGraph(g2, n);
            printf("Новые графы сгенерированы.\n");
            printf("G1:");
            printSmallMatrix(g1, n);
            printf("G2:");
            printSmallMatrix(g2, n);
            break;
        case 0:
            printf("Работа завершена.\n");
            break;
        }
    } while (choice != 0);

    return 0;
}
