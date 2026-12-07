/*
 * Лабораторная работа 15. Статический многомерный массив.
 * Задание 2. Сформировать двумерный массив целых чисел от -10 до 10
 *            (размерность 7 на 7) и транспонировать его.
 *
 * 2.1 вывод исходного и транспонированного массива;
 * 2.2 вычисления (выполняются над транспонированным массивом);
 * 2.3 число пар одинаковых соседних элементов;
 * 2.4 координаты максимального элемента (если их несколько - самого нижнего).
 *
 * Строки и столбцы для пользователя нумеруются с 1.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define N 7

/* ---------- формирование и вывод ---------- */

void fill_random(int a[N][N], int lo, int hi)
{
    int i, j;
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            a[i][j] = lo + rand() % (hi - lo + 1);
}

void print_matrix(const char *title, int a[N][N])
{
    int i, j;
    printf("%s\n", title);
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++)
            printf("%5d", a[i][j]);
        printf("\n");
    }
    printf("\n");
}

/* транспонирование "на месте": меняем местами a[i][j] и a[j][i] */
void transpose(int a[N][N])
{
    int i, j, t;
    for (i = 0; i < N; i++)
        for (j = i + 1; j < N; j++) {
            t = a[i][j];
            a[i][j] = a[j][i];
            a[j][i] = t;
        }
}

/* ---------- 2.2 вычисления ---------- */

/* 1. сумма элементов столбца col, больших limit */
int sum_col_greater(int a[N][N], int col, int limit)
{
    int i, s = 0;
    for (i = 0; i < N; i++)
        if (a[i][col] > limit)
            s += a[i][col];
    return s;
}

/* 2. сумма элементов строки row, не превышающих limit */
int sum_row_not_greater(int a[N][N], int row, int limit)
{
    int j, s = 0;
    for (j = 0; j < N; j++)
        if (a[row][j] <= limit)
            s += a[row][j];
    return s;
}

/* 3. количество ненулевых элементов строки */
int count_row_nonzero(int a[N][N], int row)
{
    int j, k = 0;
    for (j = 0; j < N; j++)
        if (a[row][j] != 0)
            k++;
    return k;
}

/* 4. количество элементов столбца, меньших limit */
int count_col_less(int a[N][N], int col, int limit)
{
    int i, k = 0;
    for (i = 0; i < N; i++)
        if (a[i][col] < limit)
            k++;
    return k;
}

/* 5. среднее арифметическое чётных элементов столбца; 0 - таких нет */
int average_col_even(int a[N][N], int col, double *avg)
{
    int i, s = 0, k = 0;
    for (i = 0; i < N; i++)
        if (a[i][col] % 2 == 0) {
            s += a[i][col];
            k++;
        }
    if (k == 0)
        return 0;
    *avg = (double)s / k;
    return 1;
}

/* 6. среднее арифметическое элементов строки, кратных трём; 0 - таких нет */
int average_row_div3(int a[N][N], int row, double *avg)
{
    int j, s = 0, k = 0;
    for (j = 0; j < N; j++)
        if (a[row][j] % 3 == 0) {
            s += a[row][j];
            k++;
        }
    if (k == 0)
        return 0;
    *avg = (double)s / k;
    return 1;
}

/* 7. сумма отрицательных элементов строки */
int sum_row_negative(int a[N][N], int row)
{
    int j, s = 0;
    for (j = 0; j < N; j++)
        if (a[row][j] < 0)
            s += a[row][j];
    return s;
}

void task_2_2(int a[N][N])
{
    double avg;

    printf("--- 2.2 Вычисления ---\n");
    printf("1) сумма элементов 2-го столбца, больших 10:      %d\n",
           sum_col_greater(a, 1, 10));
    printf("2) сумма элементов 3-й строки, не превышающих 25: %d\n",
           sum_row_not_greater(a, 2, 25));
    printf("3) количество ненулевых элементов 1-й строки:     %d\n",
           count_row_nonzero(a, 0));
    printf("4) количество элементов 2-го столбца, меньших -5: %d\n",
           count_col_less(a, 1, -5));

    if (average_col_even(a, 2, &avg))
        printf("5) среднее арифметическое чётных элементов 3-го столбца: %.2f\n", avg);
    else
        printf("5) в 3-м столбце нет чётных элементов\n");

    if (average_row_div3(a, 3, &avg))
        printf("6) среднее арифметическое элементов 4-й строки, кратных 3: %.2f\n", avg);
    else
        printf("6) в 4-й строке нет элементов, кратных 3\n");

    printf("7) сумма отрицательных элементов 5-й строки:      %d\n\n",
           sum_row_negative(a, 4));
}

/* ---------- 2.3 пары одинаковых соседних элементов ---------- */

/* соседи только в одной строке */
int pairs_in_rows(int a[N][N])
{
    int i, j, k = 0;
    for (i = 0; i < N; i++)
        for (j = 0; j < N - 1; j++)
            if (a[i][j] == a[i][j + 1])
                k++;
    return k;
}

/* соседи только в одном столбце */
int pairs_in_cols(int a[N][N])
{
    int i, j, k = 0;
    for (i = 0; i < N - 1; i++)
        for (j = 0; j < N; j++)
            if (a[i][j] == a[i + 1][j])
                k++;
    return k;
}

void task_2_3(int a[N][N])
{
    int r = pairs_in_rows(a), c = pairs_in_cols(a);

    printf("--- 2.3 Пары одинаковых соседних элементов ---\n");
    printf("в одной строке:                    %d\n", r);
    printf("в одном столбце:                   %d\n", c);
    printf("* в строках и столбцах вместе:     %d\n\n", r + c);
}

/* ---------- 2.4 максимальный элемент ---------- */

/* при нескольких максимумах выбирается самый нижний (с наибольшим номером строки) */
void find_max(int a[N][N], int *mi, int *mj)
{
    int i, j;
    *mi = 0;
    *mj = 0;
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            if (a[i][j] > a[*mi][*mj] ||
                (a[i][j] == a[*mi][*mj] && i > *mi)) {
                *mi = i;
                *mj = j;
            }
}

void task_2_4(int a[N][N])
{
    int mi, mj;
    find_max(a, &mi, &mj);
    printf("--- 2.4 Максимальный элемент ---\n");
    printf("max = %d, координаты: строка %d, столбец %d\n", a[mi][mj], mi + 1, mj + 1);
}

/* ---------- главная программа ---------- */

int main(void)
{
    int a[N][N];

    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));

    fill_random(a, -10, 10);
    print_matrix("Исходный массив 7x7:", a);       /* 2.1 */

    transpose(a);
    print_matrix("Транспонированный массив:", a);  /* 2.1 */

    task_2_2(a);
    task_2_3(a);
    task_2_4(a);
    return 0;
}
