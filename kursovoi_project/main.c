#include "process.h"

#include <locale.h>
#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Очищает буфер ввода до конца строки.
 */
static void clear_line(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

/**
 * @brief Читает одно число double из стандартного ввода.
 * @param prompt приглашение для ввода
 * @param out выходной параметр — считанное значение
 * @return 1 при успехе, 0 при ошибке
 */
static int read_double(const char* prompt, double* out)
{
    int rc;

    printf("%s", prompt);
    rc = scanf("%lf", out);
    clear_line();

    return (rc == 1) ? 1 : 0;
}

/**
 * @brief Настраивает параметры контроля по вводу пользователя.
 * @param params указатель на текущие параметры
 */
static void configure_params(ControlParams* params)
{
    double value;
    double new_min = (*params).x_min;

    printf("\n--- НАСТРОЙКА ПАРАМЕТРОВ ---\n");

    if (read_double("Введите UCL: ", &value) && value > 0.0)
        (*params).ucl = value;
    else
        fprintf(stderr, "Некорректный UCL, оставлено прежнее значение.\n");

    if (read_double("Введите x_min: ", &value))
        new_min = value;
    else
        fprintf(stderr, "Некорректный x_min, оставлено прежнее значение.\n");

    if (read_double("Введите x_max: ", &value) && value > new_min)
    {
        (*params).x_min = new_min;
        (*params).x_max = value;
    }
    else
    {
        fprintf(stderr, "Некорректный x_max, оставлено прежнее значение.\n");
    }

    printf("Параметры обновлены: UCL = %.2f, диапазон X = [%.1f; %.1f]\n",
        (*params).ucl, (*params).x_min, (*params).x_max);
}

int main(int argc, char* argv[])
{
    setlocale(LC_ALL, "");
    setlocale(LC_NUMERIC, "C");

    ControlParams params;
    params.ucl = 63.83;
    params.x_min = 1.0;
    params.x_max = 8.0;

    const char* filename;
    int choice;
    int rc;

    if (argc > 1)
        filename = argv[1];
    else
        filename = "data.txt";

    printf("Добро пожаловать!\n");
    printf("Программа мониторинга давления в рубашке реактора.\n");
    printf("Считывает X из файла, вычисляет Q и контролирует UCL.\n\n");

    do
    {
        printf("\n");
        printf("       МОНИТОРИНГ ДАВЛЕНИЯ РУБАШКИ РЕАКТОРА\n");
        printf("1. Обработать входной файл\n");
        printf("2. Информация о программе\n");
        printf("3. Проверить диапазон значений X из файла\n");
        printf("4. Настроить параметры контроля\n");
        printf("0. Выход\n");
        printf("====================================================\n");
        printf("Выберите пункт меню: ");

        rc = scanf("%d", &choice);
        clear_line();

        if (rc != 1)
        {
            fprintf(stderr, "Ошибка: введите номер пункта меню.\n");
            continue;
        }

        switch (choice)
        {
        case 1:
        {
            StatsAccumulator acc;
            FILE* fp;

            stats_init(&acc);

            fp = open_input(filename);
            if (fp == NULL)
            {
                fprintf(stderr, "Ошибка открытия файла: %s\n", filename);
                break;
            }

            process_full(fp, params, &acc);

            if (fp != stdin)
                fclose(fp);

            stats_print(&acc);
            break;
        }

        case 2:
            printf("\nИНФОРМАЦИЯ О ПРОГРАММЕ\n");
            printf("Название: Мониторинг давления рубашки реактора\n");
            printf("Верхняя контрольная граница UCL = %.2f\n", params.ucl);
            printf("Допустимый диапазон X: [%.1f; %.1f] бар\n",
                params.x_min, params.x_max);
            printf("Входной файл: %s\n", filename);
            printf("Статистика: Q[1..%d] — медиана и среднее\n", STATS_N);
            break;

        case 3:
        {
            FILE* fp = open_input(filename);

            if (fp == NULL)
            {
                fprintf(stderr, "Ошибка открытия файла: %s\n", filename);
                break;
            }

            check_range(fp, params);

            if (fp != stdin)
                fclose(fp);
            break;
        }

        case 4:
            configure_params(&params);
            break;

        case 0:
            printf("Завершение программы.\n");
            break;

        default:
            fprintf(stderr, "Ошибка: неизвестный пункт меню.\n");
        }

    } while (choice != 0);

    return 0;
}