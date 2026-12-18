
/*
 * Лабораторна робота № 4.2
 * Тема: Двовимірні динамічні масиви
 * Варіант: 14
 * Автор: Ромах Артем
 */

#include <stdio.h>
#include <stdlib.h>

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

/* Заповнення матриці за індексами елементів. */
void fill_matrix(int **M, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            M[i][j] = i + j;
}

/* Виведення матриці у табличному вигляді. */
void print_matrix(int **M, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
            printf("%7d", M[i][j]);

        printf("\n");
    }
}

/* Пошук екстремальних елементів нижче діагоналі. */
void max_min(int **A, int n, int *max_a, int *min_a)
{
    *max_a = *min_a = A[1][0];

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

    /* Послідовне порівняння сусідніх елементів. */
    for (int i = 0; i < size - 1; i++)
        for (int j = 0; j < size - i - 1; j++)
        {
            int *x = &A[j / n][j % n];
            int *y = &A[(j + 1) / n][(j + 1) % n];

            if (*x > *y)
            {
                int temp = *x;
                *x = *y;
                *y = temp;
            }
        }
}

/* Сортування елементів окремого рядка матриці. */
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

int main(void)
{
    int n = 14, m, row;
    int max_a, min_a;

    /* Введення та перевірка розміру матриці B. */
    printf("Enter number of columns for B: ");

    if (scanf("%d", &m) != 1 || m < 1 || m > 100)
    {
        printf("Invalid matrix size!\n");
        return 1;
    }

    /* Створення початкових динамічних матриць. */
    int **A = create_matrix(n, n);
    int **B = create_matrix(n, m);

    if (A == NULL || B == NULL)
    {
        free_matrix(A, n);
        free_matrix(B, n);
        return 1;
    }

    /* Формування початкових значень матриць. */
    fill_matrix(A, n, n);
    fill_matrix(B, n, m);

    printf("\nMatrix A:\n");
    print_matrix(A, n, n);

    printf("\nMatrix B:\n");
    print_matrix(B, n, m);

    /* Пошук мінімального та максимального елементів. */
    max_min(A, n, &max_a, &min_a);

    printf("\nMinimum = %d\n", min_a);
    printf("Maximum = %d\n", max_a);

    /* Транспонування та множення матриць. */
    int **T = transpose_b(B, n, m);
    int **C = mult_a_b(A, B, n, m);

    if (T == NULL || C == NULL)
    {
        free_matrix(A, n);
        free_matrix(B, n);
        free_matrix(T, m);
        free_matrix(C, n);
        return 1;
    }

    printf("\nTransposed matrix B:\n");
    print_matrix(T, m, n);

    printf("\nMatrix C = A * B:\n");
    print_matrix(C, n, m);

    /* Обчислення сум початкових матриць. */
    printf("\nRow sums of A:\n");
    sum_rows(A, n);

    printf("\nColumn sums of B:\n");
    sum_columns(B, n, m);

    /* Вибір рядка для окремого сортування. */
    printf("\nEnter row number (1-14): ");

    if (scanf("%d", &row) == 1 && row >= 1 && row <= n)
    {
        sort_row(A, n, row - 1);

        printf("\nMatrix A with sorted row:\n");
        print_matrix(A, n, n);
    }
    else
        printf("Invalid row number!\n");

    /* Сортування всіх елементів матриці A. */
    sort_matrix(A, n);

    printf("\nSorted matrix A:\n");
    print_matrix(A, n, n);

    /* Звільнення пам'яті всіх створених матриць. */
    free_matrix(A, n);
    free_matrix(B, n);
    free_matrix(T, m);
    free_matrix(C, n);

    return 0;
}
