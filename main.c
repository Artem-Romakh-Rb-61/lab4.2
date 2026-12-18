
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

/* Виведення елементів матриці у табличному вигляді. */
void print_matrix(int **M, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
            printf("%5d", M[i][j]);

        printf("\n");
    }
}

int main(void)
{
    /* Встановлення розмірів відповідно до варіанта. */
    int n = 14, m;

    printf("Enter number of columns for B: ");

    /* Перевірка кількості стовпців матриці B. */
    if (scanf("%d", &m) != 1 || m < 1 || m > 100)
    {
        printf("Invalid matrix size!\n");
        return 1;
    }

    /* Створення квадратної та прямокутної матриць. */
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

    /* Виведення сформованих матриць. */
    printf("\nMatrix A:\n");
    print_matrix(A, n, n);

    printf("\nMatrix B:\n");
    print_matrix(B, n, m);

    /* Звільнення використаної оперативної пам'яті. */
    free_matrix(A, n);
    free_matrix(B, n);

    return 0;
}
