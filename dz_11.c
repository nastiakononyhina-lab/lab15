/*
 * Домашнее задание, вариант 11.
 *
 * В двумерном массиве хранится информация о баллах, полученных
 * спортсменами-пятиборцами в каждом из пяти видов спорта
 * (в первом столбце - баллы первого спортсмена, во втором - второго и т. д.).
 * Общее число спортсменов равно 20.
 * Составить программу для расчёта общей суммы баллов,
 * набранных любым спортсменом.
 *
 * Строки массива - виды спорта (5), столбцы - спортсмены (20).
 * Значения баллов генерируются случайным образом (0..100).
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define SPORTS   5      /* число видов спорта (строки)     */
#define ATHLETES 20     /* число спортсменов (столбцы)     */
#define MAX_SCORE 100   /* максимальный балл за один вид   */

/* Заполнение массива случайными баллами */
void fill_scores(int a[SPORTS][ATHLETES])
{
    int i, j;
    for (i = 0; i < SPORTS; i++)
        for (j = 0; j < ATHLETES; j++)
            a[i][j] = rand() % (MAX_SCORE + 1);
}

/* Вывод таблицы баллов */
void print_scores(int a[SPORTS][ATHLETES])
{
    int i, j;

    printf("Баллы спортсменов (строки - виды спорта, столбцы - спортсмены)\n\n");
    printf("       ");
    for (j = 0; j < ATHLETES; j++)
        printf("%4d", j + 1);
    printf("\n");
    for (i = 0; i < SPORTS; i++) {
        printf("Вид %d: ", i + 1);
        for (j = 0; j < ATHLETES; j++)
            printf("%4d", a[i][j]);
        printf("\n");
    }
    printf("\n");
}

/* Общая сумма баллов спортсмена с номером athlete (1..ATHLETES) */
int total_score(int a[SPORTS][ATHLETES], int athlete)
{
    int i, sum = 0;
    for (i = 0; i < SPORTS; i++)
        sum += a[i][athlete - 1];
    return sum;
}

/* Ввод номера спортсмена с проверкой */
int read_athlete(void)
{
    int x, r;
    for (;;) {
        printf("Введите номер спортсмена (1-%d): ", ATHLETES);
        r = scanf("%d", &x);
        if (r == EOF)
            exit(0);                    /* конец ввода */
        if (r == 1 && x >= 1 && x <= ATHLETES)
            return x;
        printf("Ошибка: номер должен быть от 1 до %d.\n", ATHLETES);
        while (getchar() != '\n' && !feof(stdin))
            ;
    }
}

int main(void)
{
    int scores[SPORTS][ATHLETES];
    int num, i;

    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));

    fill_scores(scores);
    print_scores(scores);

    num = read_athlete();

    printf("\nБаллы спортсмена %d по видам спорта:", num);
    for (i = 0; i < SPORTS; i++)
        printf(" %d", scores[i][num - 1]);
    printf("\nОбщая сумма баллов спортсмена %d: %d\n", num, total_score(scores, num));

    return 0;
}
