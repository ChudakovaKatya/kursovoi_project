#include "process.h"

#include <math.h>
#include <string.h>

double calc_q(double x)
{
    if (x < 2.0)
        return 3.0 * (x - 2.0) + 10.0;
    else if (x <= 5.0)
        return 2.0 * sqrt(x - 1.5) + 45.0;
    else
        return (x - 5.0) * (x - 5.0) + 55.0;
}

ProcessState check_ucl(double q, ControlParams params)
{
    return (q > params.ucl) ? STATE_UCL_EXCEEDED : STATE_OK;
}

int parse_line(const char* line, double* x)
{
    char extra;

    if (sscanf(line, " %lf %c", x, &extra) != 1)
        return 0;

    return 1;
}

FILE* open_input(const char* filename)
{
    if (filename == NULL || strcmp(filename, "-") == 0)
        return stdin;

    return fopen(filename, "rt");
}

void process_file(FILE* fp, ControlParams params)
{
    char line[256];
    double x, q;
    ProcessState state;
    int line_number = 0;
    int c;

    printf("\n========== ОБРАБОТКА ФАЙЛА ==========\n\n");

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        line_number++;

        if (strchr(line, '\n') == NULL)
        {
            c = fgetc(fp);

            if (c != EOF)
            {
                while (c != '\n' && c != EOF)
                    c = fgetc(fp);

                fprintf(stderr, "Ошибка в строке %d: слишком длинная запись.\n",
                    line_number);
                continue;
            }
        }

        if (!parse_line(line, &x))
        {
            fprintf(stderr, "Ошибка в строке %d: некорректная запись.\n",
                line_number);
            continue;
        }

        if (x < params.x_min || x > params.x_max)
        {
            printf("X = %.2f   |   Q = --     |   Состояние: ВНЕ ДИАПАЗОНА [%.1f...%.1f]\n\n",
                x, params.x_min, params.x_max);
            continue;
        }

        q = calc_q(x);
        state = check_ucl(q, params);

        printf("X = %.2f   |   Q = %.2f   |   Состояние: ", x, q);

        if (state == STATE_OK)
            printf("НОРМАЛЬНЫЙ Q\n\n");
        else
            printf("ПРЕВЫШЕНО ЗНАЧЕНИЕ Q\n\n");
    }

    if (ferror(fp))
        fprintf(stderr, "\nОшибка чтения файла.\n");

    if (line_number == 0)
        printf("Файл пустой.\n");

    printf("\nОбработка файла завершена.\n");
}

void check_file_range(FILE* fp, ControlParams params)
{
    char line[256];
    double x;
    int line_number = 0;
    int c;

    printf("\n===== ПРОВЕРКА ДИАПАЗОНА X =====\n\n");

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        line_number++;

        if (strchr(line, '\n') == NULL)
        {
            c = fgetc(fp);

            if (c != EOF)
            {
                while (c != '\n' && c != EOF)
                    c = fgetc(fp);

                fprintf(stderr, "Ошибка в строке %d: слишком длинная запись.\n",
                    line_number);
                continue;
            }
        }

        if (!parse_line(line, &x))
        {
            fprintf(stderr, "Ошибка в строке %d: некорректная запись.\n",
                line_number);
            continue;
        }

        if (x >= params.x_min && x <= params.x_max)
            printf("X = %.2f - входит в диапазон [%.1f...%.1f].\n",
                x, params.x_min, params.x_max);
        else
            printf("X = %.2f - НЕ входит в диапазон [%.1f...%.1f].\n",
                x, params.x_min, params.x_max);
    }

    if (ferror(fp))
        fprintf(stderr, "\nОшибка чтения файла.\n");

    if (line_number == 0)
        printf("Файл пустой.\n");

    printf("\nПроверка завершена.\n");
}