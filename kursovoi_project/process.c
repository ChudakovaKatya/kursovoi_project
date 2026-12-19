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
 * @brief Проверяет превышение верхней контрольной границы.
 * @param q рассчитанный показатель
 * @param params параметры контроля
 * @return STATE_OK или STATE_UCL_EXCEEDED
 */
ProcessState check_ucl(double q, ControlParams params)
{
    return (q > params.ucl) ? STATE_UCL_EXCEEDED : STATE_OK;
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
 * @brief Обрабатывает входной поток в заданном режиме.
 *
 * В режиме MODE_FULL для каждого X вычисляется Q и проверяется UCL.
 * В режиме MODE_RANGE_ONLY проверяется только принадлежность X диапазону.
 *
 * @param fp открытый поток (файл или stdin)
 * @param params параметры контроля
 * @param mode режим обработки
 */
void process_stream(FILE* fp, ControlParams params, ProcessMode mode)
{
    double x, q;
    ProcessState state;
    int line_number = 0;
    int rc;

    if (mode == MODE_FULL)
        printf("\n========== ОБРАБОТКА ФАЙЛА ==========\n\n");
    else
        printf("\n===== ПРОВЕРКА ДИАПАЗОНА X =====\n\n");

    while ((rc = fscanf(fp, "%lf", &x)) == 1)
    {
        line_number++;

        if (x < params.x_min || x > params.x_max)
        {
            if (mode == MODE_FULL)
                printf("X = %.2f   |   Q = --     |   СОСТОЯНИЕ: ВНЕ ДИАПАЗОНА [%.1f...%.1f]\n\n",
                    x, params.x_min, params.x_max);
            else
                printf("X = %.2f - НЕ ВХОДИТ В ДИАПАЗОН [%.1f...%.1f].\n",
                    x, params.x_min, params.x_max);
            continue;
        }

        if (mode == MODE_RANGE_ONLY)
        {
            printf("X = %.2f - ВХОДИТ В ДИАПАЗОН [%.1f...%.1f].\n",
                x, params.x_min, params.x_max);
            continue;
        }

        q = calc_q(x);
        state = check_ucl(q, params);

        printf("X = %.2f   |   Q = %.2f   |   СОСТОЯНИЕ: ", x, q);

        if (state == STATE_OK)
            printf("НОРМАЛЬНЫЙ Q\n\n");
        else
            printf("ПРЕВЫШЕНО ЗНАЧЕНИЕ Q\n\n");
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

    if (mode == MODE_FULL)
        printf("\nОБРАБОТКА ФАЙЛА ЗАВЕРШЕНА.\n");
    else
        printf("\nПРОВЕРКА ЗАВЕРШЕНА.\n");
}