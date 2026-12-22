#include "stats.h"

#include <stdio.h>

/**
 * @brief Инициализирует накопитель.
 * @param acc указатель на накопитель
 */
void stats_init(StatsAccumulator* acc)
{
    (*acc).count = 0;
}

/**
 * @brief Добавляет значение Q в накопитель.
 * @param acc указатель на накопитель
 * @param q значение Q
 * @return 1 — добавлено, 0 — буфер полон
 */
int stats_add(StatsAccumulator* acc, double q)
{
    if ((*acc).count >= STATS_N)
        return 0;

    (*acc).q[(*acc).count] = q;
    (*acc).count++;
    return 1;
}

/**
 * @brief Среднее арифметическое накопленных Q.
 * @param acc указатель на накопитель
 * @return среднее или 0.0, если данных нет
 */
double stats_mean(const StatsAccumulator* acc)
{
    double sum = 0.0;
    int i;

    if ((*acc).count == 0)
        return 0.0;

    for (i = 0; i < (*acc).count; i++)
        sum += (*acc).q[i];

    return sum / (*acc).count;
}

/**
 * @brief Медиана накопленных Q.
 * @param acc указатель на накопитель
 * @return медиана или 0.0, если данных нет
 */
double stats_median(const StatsAccumulator* acc)
{
    double tmp[STATS_N];
    int n = (*acc).count;
    int i, j;

    if (n == 0)
        return 0.0;

    for (i = 0; i < n; i++)
        tmp[i] = (*acc).q[i];

    /* сортировка вставками */
    for (i = 1; i < n; i++)
    {
        double key = tmp[i];
        j = i - 1;
        while (j >= 0 && tmp[j] > key)
        {
            tmp[j + 1] = tmp[j];
            j--;
        }
        tmp[j + 1] = key;
    }

    if (n % 2 == 1)
        return tmp[n / 2];

    return 0.5 * (tmp[n / 2 - 1] + tmp[n / 2]);
}

/**
 * @brief Выводит статистику Q[1..STATS_N] в stdout.
 * @param acc указатель на накопитель
 */
void stats_print(const StatsAccumulator* acc)
{
    if ((*acc).count == 0)
    {
        printf("Статистика Q[1..%d]: нет данных.\n", STATS_N);
        return;
    }

    printf("\n===== СТАТИСТИКА Q[1..%d] =====\n", STATS_N);
    printf("Накоплено значений Q: %d\n", (*acc).count);
    printf("Среднее Q = %.4f\n", stats_mean(acc));
    printf("Медиана Q = %.4f\n", stats_median(acc));
}