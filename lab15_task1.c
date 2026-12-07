/*
 * Лабораторная работа 15. Статический многомерный массив.
 * Задание 1. Создать и заполнить статический двумерный массив,
 *            размерность которого задаётся пользователем.
 *
 * Принципы заполнения (п. 1 задания):
 *   1) сумма индексов элемента;
 *   2) буква, порядковый номер которой в алфавите равен номеру столбца;
 *   3) целая часть - первый индекс, дробная - второй индекс;
 *   4) отношение порядкового номера элемента к номеру столбца;
 *   5) случайное вещественное в интервале от номера строки до номера столбца+1;
 *   6) целое: единицы - номер строки, тысячи - номер столбца.
 *
 * Нумерация строк и столбцов для пользователя начинается с 1,
 * индексы в программе (как в C) - с 0.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <locale.h>

#define MAX 50            /* максимально допустимый размер массива */

/* ---------- ввод ---------- */

/* Ввод целого числа в диапазоне [lo; hi] с проверкой */
int read_int(const char *prompt, int lo, int hi)
{
    int x, r;
    for (;;) {
        printf("%s", prompt);
        r = scanf("%d", &x);
        if (r == EOF)
            exit(0);                    /* конец ввода */
        if (r == 1 && x >= lo && x <= hi)
            return x;
        printf("  Ошибка: нужно целое число от %d до %d.\n", lo, hi);
        while (getchar() != '\n' && !feof(stdin))   /* очистка буфера ввода */
            ;
    }
}

/* ---------- п. 1: заполнение массива ---------- */

void fill_array(double a[][MAX], int n, int m, int mode)
{
    int i, j;
    double div = (m > 10) ? 100.0 : 10.0;   /* для дробной части (принцип 3) */

    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            switch (mode) {
            case 1:                          /* сумма индексов */
                a[i][j] = i + j;
                break;
            case 2:                          /* буква по номеру столбца */
                a[i][j] = 'A' + j % 26;
                break;
            case 3:                          /* i - целая часть, j - дробная */
                a[i][j] = i + j / div;
                break;
            case 4:                          /* (номер элемента) / (номер столбца) */
                a[i][j] = (double)(i * m + j + 1) / (j + 1);
                break;
            case 5: {                        /* случайное в [строка; столбец+1] */
                double lo = i + 1, hi = j + 2, t;
                if (lo > hi) { t = lo; lo = hi; hi = t; }
                a[i][j] = lo + (hi - lo) * rand() / RAND_MAX;
                break;
            }
            case 6:                          /* тысячи - столбец, единицы - строка */
                a[i][j] = (j + 1) * 1000 + (i + 1);
                break;
            }
        }
    }
}

/* ---------- п. 2: вывод таблицы с индексами ---------- */

void print_cell(double v, int mode, int width)
{
    if (mode == 2)
        printf("%*c", width, (char)(int)v);
    else if (mode == 1 || mode == 6)
        printf("%*d", width, (int)v);
    else
        printf("%*.2f", width, v);
}

void print_table(double a[][MAX], int n, int m, int mode)
{
    int i, j, w = (mode == 6) ? 7 : 8;
    char head[16];

    printf("\n      ");
    for (j = 0; j < m; j++) {                      /* заголовки столбцов */
        sprintf(head, "[%d]", j + 1);
        printf("%*s", w, head);
    }
    printf("\n");
    for (i = 0; i < n; i++) {
        printf("[%2d]  ", i + 1);                  /* номер строки */
        for (j = 0; j < m; j++)
            print_cell(a[i][j], mode, w);
        printf("\n");
    }
    printf("\n");
}

/* ---------- п. 3: элементы в заданных местах ---------- */

void print_special(double a[][MAX], int n, int m, int mode)
{
    printf("--- Задание 3: отдельные элементы ---\n");

    printf("1) правый верхний угол  a[1][%d] = ", m);
    print_cell(a[0][m - 1], mode, 0);
    printf("\n2) левый нижний угол    a[%d][1] = ", n);
    print_cell(a[n - 1][0], mode, 0);
    printf("\n3) правый нижний угол   a[%d][%d] = ", n, m);
    print_cell(a[n - 1][m - 1], mode, 0);
    printf("\n4) левый верхний угол   a[1][1] = ");
    print_cell(a[0][0], mode, 0);
    printf("\n");

    if (n >= 2) {
        printf("5) во второй строке     a[2][1] = ");
        print_cell(a[1][0], mode, 0);
        printf("\n");
    } else {
        printf("5) второй строки нет (n < 2)\n");
    }

    if (m >= 2) {
        printf("6) в предпоследнем столбце a[1][%d] = ", m - 1);
        print_cell(a[0][m - 2], mode, 0);
        printf("\n");
    } else {
        printf("6) предпоследнего столбца нет (m < 2)\n");
    }
    printf("\n");
}

/* ---------- п. 4: поиск элементов ---------- */

/* а) минимальный элемент в заданной строке; возвращает индекс столбца */
int min_in_row(double a[][MAX], int m, int row)
{
    int j, jmin = 0;
    for (j = 1; j < m; j++)
        if (a[row][j] < a[row][jmin])
            jmin = j;
    return jmin;
}

/* б) максимальный элемент в указанном столбце; возвращает индекс строки */
int max_in_col(double a[][MAX], int n, int col)
{
    int i, imax = 0;
    for (i = 1; i < n; i++)
        if (a[i][col] > a[imax][col])
            imax = i;
    return imax;
}

/* в) поиск значения на диагоналях; возвращает число найденных элементов */
int find_on_diagonals(double a[][MAX], int n, int m, double v, int mode)
{
    int k, found = 0, len = (n < m) ? n : m;

    for (k = 0; k < len; k++) {
        if (fabs(a[k][k] - v) <= 0.005) {
            printf("   найдено на главной диагонали: a[%d][%d] = ", k + 1, k + 1);
            print_cell(a[k][k], mode, 0);
            printf("\n");
            found++;
        }
        /* побочная диагональ (от правого верхнего угла) */
        if (fabs(a[k][m - 1 - k] - v) <= 0.005 && !(k == m - 1 - k)) {
            printf("   найдено на побочной диагонали: a[%d][%d] = ", k + 1, m - k);
            print_cell(a[k][m - 1 - k], mode, 0);
            printf("\n");
            found++;
        }
    }
    return found;
}

void task4(double a[][MAX], int n, int m, int mode)
{
    int row, col, j, i;
    double v;

    printf("--- Задание 4: поиск элементов ---\n");

    row = read_int("а) Номер строки для поиска минимума: ", 1, n);
    j = min_in_row(a, m, row - 1);
    printf("   минимум в строке %d: a[%d][%d] = ", row, row, j + 1);
    print_cell(a[row - 1][j], mode, 0);
    printf("\n");

    col = read_int("б) Номер столбца для поиска максимума: ", 1, m);
    i = max_in_col(a, n, col - 1);
    printf("   максимум в столбце %d: a[%d][%d] = ", col, i + 1, col);
    print_cell(a[i][col - 1], mode, 0);
    printf("\n");

    printf("в) Искомое значение на диагонали: ");
    if (mode == 2) {
        char c;
        scanf(" %c", &c);
        v = c;
    } else {
        int r;
        while ((r = scanf("%lf", &v)) != 1) {
            if (r == EOF)
                exit(0);
            printf("  Ошибка ввода, повторите: ");
            while (getchar() != '\n' && !feof(stdin))
                ;
        }
    }
    if (find_on_diagonals(a, n, m, v, mode) == 0)
        printf("   такого значения на диагоналях нет\n");
    printf("\n");
}

/* ---------- главная программа ---------- */

int main(void)
{
    static double a[MAX][MAX];   /* статический двумерный массив */
    int n, m, mode;

    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));

    printf("Статический двумерный массив (не более %dx%d)\n", MAX, MAX);
    n = read_int("Введите количество строк:   ", 1, MAX);
    m = read_int("Введите количество столбцов: ", 1, MAX);

    for (;;) {
        printf("\nПринцип заполнения:\n"
               " 1 - сумма индексов\n"
               " 2 - буква по номеру столбца\n"
               " 3 - целая часть = 1-й индекс, дробная = 2-й индекс\n"
               " 4 - номер элемента / номер столбца\n"
               " 5 - случайное вещественное от номера строки до номера столбца+1\n"
               " 6 - тысячи = номер столбца, единицы = номер строки\n"
               " 0 - выход\n");
        mode = read_int("Ваш выбор: ", 0, 6);
        if (mode == 0)
            break;

        fill_array(a, n, m, mode);          /* 1. создать и заполнить */
        print_table(a, n, m, mode);         /* 2. вывод таблицей */
        print_special(a, n, m, mode);       /* 3. отдельные элементы */
        task4(a, n, m, mode);               /* 4. поиск элементов */
    }
    return 0;
}
