#include "process.h"

#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Настраивает параметры контроля по вводу пользователя.
 * @param params указатель на текущие параметры
 */
static void configure_params(ControlParams* params)
{
    char input[100];
    double ucl, x_min, x_max;

    printf("\n--- НАСТРОЙКА ПАРАМЕТРОВ ---\n");

    printf("Введите UCL (текущее %.2f): ", params->ucl);
    if (fgets(input, sizeof(input), stdin) == NULL)
        return;
    if (sscanf(input, " %lf", &ucl) == 1 && ucl > 0.0)
        params->ucl = ucl;
    else
        fprintf(stderr, "Некорректный UCL, оставлено прежнее значение.\n");

    printf("Введите x_min (текущее %.2f): ", params->x_min);
    if (fgets(input, sizeof(input), stdin) == NULL)
        return;
    if (sscanf(input, " %lf", &x_min) == 1)
        params->x_min = x_min;
    else
        fprintf(stderr, "Некорректный x_min, оставлено прежнее значение.\n");

    printf("Введите x_max (текущее %.2f): ", params->x_max);
    if (fgets(input, sizeof(input), stdin) == NULL)
        return;
    if (sscanf(input, " %lf", &x_max) == 1 && x_max > params->x_min)
        params->x_max = x_max;
    else
        fprintf(stderr, "Некорректный x_max, оставлено прежнее значение.\n");

    printf("Параметры обновлены: UCL = %.2f, диапазон X = [%.1f; %.1f]\n",
        params->ucl, params->x_min, params->x_max);
}

int main(int argc, char* argv[])
{
    setlocale(LC_CTYPE, "RUS");
    setlocale(LC_NUMERIC, "C");

    ControlParams params;
    params.ucl = 63.83;
    params.x_min = 1.0;
    params.x_max = 8.0;

    const char* filename;
    char input[100];
    char extra;
    int choice;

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

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            fprintf(stderr, "Ошибка чтения команды.\n");
            break;
        }

        if (sscanf(input, " %d %c", &choice, &extra) != 1)
        {
            fprintf(stderr, "Ошибка: введите номер пункта меню.\n");
            continue;
        }

        switch (choice)
        {
        case 1:
        {
            FILE* fp = open_input(filename);

            if (fp == NULL)
            {
                fprintf(stderr, "Ошибка открытия файла: %s\n", filename);
                break;
            }

            process_file(fp, params);

            if (fp != stdin)
                fclose(fp);
            break;
        }

        case 2:
            printf("\nИНФОРМАЦИЯ О ПРОГРАММЕ\n");
            printf("Название: Мониторинг давления рубашки реактора\n");
            printf("Верхняя контрольная граница UCL = %.2f\n", params.ucl);
            printf("Допустимый диапазон X: [%.1f; %.1f] бар\n",
                params.x_min, params.x_max);
            printf("Входной файл: %s\n", filename);
            break;

        case 3:
        {
            FILE* fp = open_input(filename);

            if (fp == NULL)
            {
                fprintf(stderr, "Ошибка открытия файла: %s\n", filename);
                break;
            }

            check_file_range(fp, params);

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