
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

    /* Виділення пам'яті для кожного рядка матриці. */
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

/* Заповнення матриці за індексами її елементів. */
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
            printf("%5d", M[i][j]);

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

/*
 * Транспонування матриці B шляхом заміни
 * рядків стовпцями.
 * Функція повертає вказівник на нову матрицю.
 */
int **transpose_b(int **B, int rows, int cols)
{
    /* Створення матриці зі зміненими розмірами. */
    int **T = create_matrix(cols, rows);

    if (T == NULL)
        return NULL;

    /* Перенесення елементів зі зміною індексів. */
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            T[j][i] = B[i][j];

    return T;
}

int main(void)
{
    int n = 14, m;
    int max_a, min_a;

    /* Введення кількості стовпців матриці B. */
    printf("Enter number of columns for B: ");

    if (scanf("%d", &m) != 1 || m < 1 || m > 100)
    {
        printf("Invalid matrix size!\n");
        return 1;
    }

    /* Створення двовимірних динамічних масивів. */
    int **A = create_matrix(n, n);
    int **B = create_matrix(n, m);

    /* Контроль успішності виділення пам'яті. */
    if (A == NULL || B == NULL)
    {
        printf("Memory allocation error!\n");
        free_matrix(A, n);
        free_matrix(B, n);
        return 1;
    }

    /* Формування початкових значень матриць. */
    fill_matrix(A, n, n);
    fill_matrix(B, n, m);

    /* Виведення матриць перед обробкою. */
    printf("\nMatrix A:\n");
    print_matrix(A, n, n);

    printf("\nMatrix B:\n");
    print_matrix(B, n, m);

    /* Пошук мінімального та максимального елементів. */
    max_min(A, n, &max_a, &min_a);

    printf("\nBelow the main diagonal:\n");
    printf("Minimum = %d\n", min_a);
    printf("Maximum = %d\n", max_a);

    /* Формування транспонованої матриці. */
    int **T = transpose_b(B, n, m);

    if (T == NULL)
    {
        printf("Memory allocation error!\n");
        free_matrix(A, n);
        free_matrix(B, n);
        return 1;
    }

    /* Виведення результату транспонування. */
    printf("\nTransposed matrix B:\n");
    print_matrix(T, m, n);

    /* Звільнення пам'яті всіх створених матриць. */
    free_matrix(A, n);
    free_matrix(B, n);
    free_matrix(T, m);

    return 0;
}
