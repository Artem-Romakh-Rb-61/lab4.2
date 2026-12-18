
/*
 * Лабораторна робота № 4.2
 * Тема: Двовимірні динамічні масиви
 * Варіант: 14
 * Автор: Ромах Артем
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Звільнення динамічно виділеної пам'яті матриці. */
void free_matrix(int **M, int rows)
{
    if (M == NULL)
        return;

    for (int i = 0; i < rows; i++)
        free(M[i]);

    free(M);
}

/* Створення динамічної матриці заданого розміру. */
int **create_matrix(int rows, int cols)
{
    int **M = malloc(rows * sizeof(*M));

    if (M == NULL)
        return NULL;

    /* Виділення пам'яті для кожного рядка. */
    for (int i = 0; i < rows; i++)
    {
        M[i] = malloc(cols * sizeof(*M[i]));

        if (M[i] == NULL)
        {
            free_matrix(M, i);
            return NULL;
        }
    }

    return M;
}

/* Заповнення матриці обраним користувачем способом. */
int fill_matrix(int **M, int rows, int cols, int mode)
{
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
        {
            /* Ручне введення елементів матриці. */
            if (mode == 1)
            {
                printf("[%d][%d] = ", i + 1, j + 1);

                if (scanf("%d", &M[i][j]) != 1 ||
                    M[i][j] < -1000 || M[i][j] > 1000)
                    return 0;
            }

            /* Генерування випадкових цілих чисел. */
            else if (mode == 2)
                M[i][j] = rand() % 100;

            /* Формування елементів за формулою. */
            else
                M[i][j] = i + j;
        }

    return 1;
}

/* Виведення матриці у табличному вигляді. */
void print_matrix(int **M, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
            printf("%10d", M[i][j]);

        printf("\n");
    }
}

/* Пошук екстремальних елементів нижче діагоналі. */
void max_min(int **A, int n, int *max_a, int *min_a)
{
    *max_a = *min_a = A[1][0];

    /* Перебір елементів нижче головної діагоналі. */
    for (int i = 1; i < n; i++)
        for (int j = 0; j < i; j++)
        {
            if (A[i][j] > *max_a)
                *max_a = A[i][j];

            if (A[i][j] < *min_a)
                *min_a = A[i][j];
        }
}

/* Створення транспонованої матриці B. */
int **transpose_b(int **B, int rows, int cols)
{
    int **T = create_matrix(cols, rows);

    if (T == NULL)
        return NULL;

    /* Заміна рядків стовпцями. */
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            T[j][i] = B[i][j];

    return T;
}

/* Обчислення матричного добутку A та B. */
int **mult_a_b(int **A, int **B, int n, int m)
{
    int **C = create_matrix(n, m);

    if (C == NULL)
        return NULL;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
        {
            C[i][j] = 0;

            /* Накопичення суми добутків елементів. */
            for (int k = 0; k < n; k++)
                C[i][j] += A[i][k] * B[k][j];
        }

    return C;
}

/* Сортування всіх елементів матриці за зростанням. */
void sort_matrix(int **A, int n)
{
    int size = n * n;

    for (int i = 0; i < size - 1; i++)
        for (int j = 0; j < size - i - 1; j++)
        {
            int *x = &A[j / n][j % n];
            int *y = &A[(j + 1) / n][(j + 1) % n];

            /* Обмін сусідніх невпорядкованих елементів. */
            if (*x > *y)
            {
                int temp = *x;
                *x = *y;
                *y = temp;
            }
        }
}

/* Сортування елементів обраного рядка матриці. */
void sort_row(int **A, int n, int row)
{
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (A[row][j] > A[row][j + 1])
            {
                int temp = A[row][j];
                A[row][j] = A[row][j + 1];
                A[row][j + 1] = temp;
            }
}

/* Обчислення та виведення сум рядків матриці A. */
void sum_rows(int **A, int n)
{
    for (int i = 0; i < n; i++)
    {
        int sum = 0;

        for (int j = 0; j < n; j++)
            sum += A[i][j];

        printf("Row %d: %d\n", i + 1, sum);
    }
}

/* Обчислення та виведення сум стовпців матриці B. */
void sum_columns(int **B, int n, int m)
{
    for (int j = 0; j < m; j++)
    {
        int sum = 0;

        for (int i = 0; i < n; i++)
            sum += B[i][j];

        printf("Column %d: %d\n", j + 1, sum);
    }
}

/* Формування текстового інтерфейсу користувача. */
void print_menu(void)
{
    printf("\n========== MENU ==========\n");
    printf("1. Show matrices\n");
    printf("2. Minimum and maximum\n");
    printf("3. Transpose matrix B\n");
    printf("4. Multiply A and B\n");
    printf("5. Sort matrix A\n");
    printf("6. Sort selected row\n");
    printf("7. Row and column sums\n");
    printf("0. Exit\n");
    printf("Select option: ");
}

int main(void)
{
    int n = 14, m, mode, choice, row;
    int max_a, min_a;

    /* Ініціалізація генератора випадкових чисел. */
    srand((unsigned int)time(NULL));

    printf("===== LABORATORY WORK 4.2 =====\n");
    printf("Variant 14\n");

    /* Введення та перевірка розміру матриці B. */
    printf("Enter number of columns for B: ");

    if (scanf("%d", &m) != 1 || m < 1 || m > 100)
    {
        printf("Invalid matrix size!\n");
        return 1;
    }

    /* Вибір способу формування елементів матриць. */
    printf("\n1. Manual input (-1000 to 1000)\n");
    printf("2. Random values\n");
    printf("3. Formula i + j\n");
    printf("Select filling method: ");

    if (scanf("%d", &mode) != 1 || mode < 1 || mode > 3)
    {
        printf("Invalid filling method!\n");
        return 1;
    }

    /* Створення початкових динамічних матриць. */
    int **A = create_matrix(n, n);
    int **B = create_matrix(n, m);

    if (A == NULL || B == NULL)
    {
        printf("Memory allocation error!\n");
        free_matrix(A, n);
        free_matrix(B, n);
        return 1;
    }

    /* Заповнення матриць обраним способом. */
    printf("\nFilling matrix A:\n");
    int success = fill_matrix(A, n, n, mode);

    if (success)
    {
        printf("\nFilling matrix B:\n");
        success = fill_matrix(B, n, m, mode);
    }

    if (!success)
    {
        printf("Invalid matrix element!\n");
        free_matrix(A, n);
        free_matrix(B, n);
        return 1;
    }

    /* Циклічне виконання операцій над матрицями. */
    do
    {
        print_menu();

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");
            break;
        }

        switch (choice)
        {
            case 1:
                /* Відображення поточного стану матриць. */
                printf("\nMatrix A:\n");
                print_matrix(A, n, n);

                printf("\nMatrix B:\n");
                print_matrix(B, n, m);
                break;

            case 2:
                /* Пошук мінімуму та максимуму. */
                printf("\nMatrix A:\n");
                print_matrix(A, n, n);

                max_min(A, n, &max_a, &min_a);

                printf("Minimum = %d\n", min_a);
                printf("Maximum = %d\n", max_a);
                break;

            case 3:
            {
                /* Транспонування початкової матриці B. */
                printf("\nMatrix B:\n");
                print_matrix(B, n, m);

                int **T = transpose_b(B, n, m);

                if (T != NULL)
                {
                    printf("\nTransposed matrix B:\n");
                    print_matrix(T, m, n);
                    free_matrix(T, m);
                }
                else
                    printf("Memory allocation error!\n");

                break;
            }

            case 4:
            {
                /* Обчислення матричного добутку. */
                printf("\nMatrix A:\n");
                print_matrix(A, n, n);

                printf("\nMatrix B:\n");
                print_matrix(B, n, m);

                int **C = mult_a_b(A, B, n, m);

                if (C != NULL)
                {
                    printf("\nMatrix C = A * B:\n");
                    print_matrix(C, n, m);
                    free_matrix(C, n);
                }
                else
                    printf("Memory allocation error!\n");

                break;
            }

            case 5:
                /* Сортування всіх елементів матриці A. */
                printf("\nOriginal matrix A:\n");
                print_matrix(A, n, n);

                sort_matrix(A, n);

                printf("\nSorted matrix A:\n");
                print_matrix(A, n, n);
                break;

            case 6:
                /* Сортування окремого рядка матриці. */
                printf("Enter row number (1-14): ");

                if (scanf("%d", &row) != 1)
                {
                    printf("Invalid input!\n");
                    choice = 0;
                    break;
                }

                if (row >= 1 && row <= n)
                {
                    printf("\nOriginal matrix A:\n");
                    print_matrix(A, n, n);

                    sort_row(A, n, row - 1);

                    printf("\nSorted row:\n");
                    print_matrix(A, n, n);
                }
                else
                    printf("Invalid row number!\n");

                break;

            case 7:
                /* Обчислення сум рядків і стовпців. */
                printf("\nMatrix A:\n");
                print_matrix(A, n, n);

                printf("\nRow sums:\n");
                sum_rows(A, n);

                printf("\nMatrix B:\n");
                print_matrix(B, n, m);

                printf("\nColumn sums:\n");
                sum_columns(B, n, m);
                break;

            case 0:
                /* Завершення роботи програми. */
                printf("Program completed.\n");
                break;

            default:
                printf("Invalid option!\n");
        }

    } while (choice != 0);

    /* Остаточне звільнення динамічної пам'яті. */
    free_matrix(A, n);
    free_matrix(B, n);

    return 0;
}
