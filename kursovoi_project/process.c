#include "process.h"

#include <math.h>
#include <string.h>

/**
 * @brief Вычисляет показатель Q по кусочно-заданной формуле.
 * @param x входное значение давления, бар
 * @return значение Q
 */
double calc_q(double x)
{
    if (x < 2.0)
        return 3.0 * (x - 2.0) + 10.0;
    else if (x <= 5.0)
        return 2.0 * sqrt(x - 1.5) + 45.0;
    else
        return (x - 5.0) * (x - 5.0) + 55.0;
}

/**
 * @brief Классифицирует состояние одного измерения.
 *
 * Если X вне допустимого диапазона [x_min; x_max], возвращает
 * STATE_OUT_OF_RANGE. Иначе сравнивает Q с UCL и возвращает
 * STATE_UCL_EXCEEDED или STATE_OK.
 *
 * @param x входное значение давления
 * @param q рассчитанный показатель Q
 * @param params параметры контроля
 * @return одно из состояний ProcessState
 */
ProcessState classify_state(double x, double q, ControlParams params)
{
    if (x < params.x_min || x > params.x_max)
        return STATE_OUT_OF_RANGE;

    return (q > params.ucl) ? STATE_UCL_EXCEEDED : STATE_OK;
}

/**
 * @brief Проверяет превышение верхней контрольной границы.
 * @param q рассчитанный показатель
 * @param ucl верхняя контрольная граница
 * @return 1 — превышено, 0 — нет
 */
int check_ucl(double q, double ucl)
{
    return (q > ucl) ? 1 : 0;
}

/**
 * @brief Открывает файл или возвращает stdin, если имя равно "-".
 * @param filename имя файла или "-"
 * @return указатель на поток или NULL при ошибке
 */
FILE* open_input(const char* filename)
{
    if (filename == NULL || strcmp(filename, "-") == 0)
        return stdin;

    return fopen(filename, "rt");
}

/**
 * @brief Полная обработка входного потока.
 *
 * Для каждого значения X:
 *  - проверяется принадлежность диапазону [x_min; x_max];
 *  - если X в диапазоне, вычисляется Q;
 *  - определяется состояние через classify_state();
 *  - результат выводится в stdout;
 *  - вычисленное Q добавляется в накопитель acc (если acc != NULL).
 *
 * @param fp открытый поток (файл или stdin)
 * @param params параметры контроля
 * @param acc накопитель Q для статистики (может быть NULL)
 */
void process_full(FILE* fp, ControlParams params, StatsAccumulator* acc)
{
    double x, q;
    ProcessState state;
    int line_number = 0;
    int rc;

    printf("\n========== ОБРАБОТКА ФАЙЛА ==========\n\n");

    while ((rc = fscanf(fp, "%lf", &x)) == 1)
    {
        line_number++;

        if (x < params.x_min || x > params.x_max)
        {
            printf("X = %.2f   |   Q = --     |   СОСТОЯНИЕ: ВНЕ ДИАПАЗОНА [%.1f...%.1f]\n\n",
                x, params.x_min, params.x_max);
            continue;
        }

        q = calc_q(x);
        state = classify_state(x, q, params);

        printf("X = %.2f   |   Q = %.2f   |   СОСТОЯНИЕ: ", x, q);

        if (state == STATE_OK)
            printf("НОРМАЛЬНЫЙ Q\n\n");
        else if (state == STATE_UCL_EXCEEDED)
            printf("ПРЕВЫШЕНО ЗНАЧЕНИЕ Q\n\n");
        else
            printf("ВНЕ ДИАПАЗОНА [%.1f...%.1f]\n\n",
                params.x_min, params.x_max);

        if (acc != NULL)
            stats_add(acc, q);
    }

    if (rc == 0)
    {
        fprintf(stderr, "ОШИБКА В СТРОКЕ %d: НЕКОРРЕКТНАЯ ЗАПИСЬ.\n",
            line_number + 1);
        /* пропускаем остаток некорректной строки */
        while ((rc = fgetc(fp)) != '\n' && rc != EOF)
            ;
    }

    if (ferror(fp))
        fprintf(stderr, "\nОШИБКА ЧТЕНИЯ ФАЙЛА.\n");

    if (line_number == 0)
        printf("ФАЙЛ ПУСТОЙ.\n");

    printf("\nОБРАБОТКА ФАЙЛА ЗАВЕРШЕНА.\n");
}

/**
 * @brief Проверяет только принадлежность X допустимому диапазону.
 *
 * Q не вычисляется, накопление статистики не выполняется.
 *
 * @param fp открытый поток (файл или stdin)
 * @param params параметры контроля
 */
void check_range(FILE* fp, ControlParams params)
{
    double x;
    int line_number = 0;
    int rc;

    printf("\n===== ПРОВЕРКА ДИАПАЗОНА X =====\n\n");

    while ((rc = fscanf(fp, "%lf", &x)) == 1)
    {
        line_number++;

        if (x < params.x_min || x > params.x_max)
            printf("X = %.2f - НЕ ВХОДИТ В ДИАПАЗОН [%.1f...%.1f].\n",
                x, params.x_min, params.x_max);
        else
            printf("X = %.2f - ВХОДИТ В ДИАПАЗОН [%.1f...%.1f].\n",
                x, params.x_min, params.x_max);
    }

    if (rc == 0)
    {
        fprintf(stderr, "ОШИБКА В СТРОКЕ %d: НЕКОРРЕКТНАЯ ЗАПИСЬ.\n",
            line_number + 1);
        while ((rc = fgetc(fp)) != '\n' && rc != EOF)
            ;
    }

    if (ferror(fp))
        fprintf(stderr, "\nОШИБКА ЧТЕНИЯ ФАЙЛА.\n");

    if (line_number == 0)
        printf("ФАЙЛ ПУСТОЙ.\n");

    printf("\nПРОВЕРКА ЗАВЕРШЕНА.\n");
}