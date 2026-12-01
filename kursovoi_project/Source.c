#include <stdio.h>
#include <locale.h>
#include <math.h>
#include <string.h>

#define UCL 63.83

double calc_q(double x);
int proverca_Q(double Q);
void print_result(double x, double Q, int state);
void process_file(const char* filename);
void check_file_range(const char* filename);

int main(void)
{
    setlocale(LC_CTYPE, "RUS");
    setlocale(LC_NUMERIC, "C");

    int choice;
    char input[100];
    char extra;

    const char filename[] = "data.txt";

    do
    {
        printf("\n");
       
        printf("       МОНИТОРИНГ ДАВЛЕНИЯ РУБАШКИ РЕАКТОРА\n");
     
        printf("1. Обработать входной файл\n");
        printf("2. Информация о программе\n");
        printf("3. Проверить диапазон значений X из файла\n");
        printf("0. Выход\n");
        printf("====================================================\n");
        printf("Выберите пункт меню: ");

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            printf("Ошибка чтения команды.\n");
            break;
        }

        if (sscanf(input, " %d %c", &choice, &extra) != 1)
        {
            printf("Ошибка: введите номер пункта меню.\n");
            continue;
        }

        switch (choice)
        {
        case 1:
            process_file(filename);
            break;

        case 2:
            printf("\nИНФОРМАЦИЯ О ПРОГРАММЕ\n");
            printf("Название: Мониторинг давления рубашки реактора\n");
            printf("Верхняя контрольная граница UCL = %.2f\n", UCL);
            printf("Допустимый диапазон X: [1; 8] бар\n");
            printf("Входной файл: %s\n", filename);
            break;

        case 3:
            check_file_range(filename);
            break;

        case 0:
            printf("Завершение программы.\n");
            break;

        default:
            printf("Ошибка: неизвестный пункт меню.\n");
        }

    } while (choice != 0);

    return 0;
}

void process_file(const char* filename)
{
    FILE* fp;
    char line[256];
    char extra;

    double x, Q;
    int state;

    int line_number = 0;
    int c;

    fp = fopen(filename, "rt");

    if (fp == NULL)
    {
        printf("\nОшибка открытия файла: %s\n", filename);
        return;
    }

    printf("\n========== ОБРАБОТКА ФАЙЛА ==========\n");
    printf("Имя файла: %s\n\n", filename);

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        line_number++;

        if (strchr(line, '\n') == NULL)
        {
            c = fgetc(fp);

            if (c != EOF)
            {
                while (c != '\n' && c != EOF)
                {
                    c = fgetc(fp);
                }

                printf("Ошибка в строке %d: слишком длинная запись.\n",
                    line_number);
                continue;
            }
        }

        if (sscanf(line, " %lf %c", &x, &extra) != 1)
        {
            printf("Ошибка в строке %d: некорректная запись.\n",
                line_number);
            continue;
        }

        if (!(x >= 1.0 && x <= 8.0))
        {
            printf("X = %.2f   |   Q = --     |   Состояние: ВНЕ ДИАПАЗОНА [1...8]\n\n", x);
            continue;
        }

        Q = calc_q(x);

        state = proverca_Q(Q);

        print_result(x, Q, state);
    }

    if (ferror(fp))
    {
        printf("\nОшибка чтения файла.\n");
    }

    if (line_number == 0)
    {
        printf("Файл пустой.\n");
    }

    fclose(fp);

    printf("\nОбработка файла завершена.\n");
}

void check_file_range(const char* filename)
{
    FILE* fp;
    char line[256];
    char extra;

    double x;
    int line_number = 0;
    int c;

    fp = fopen(filename, "rt");

    if (fp == NULL)
    {
        printf("\nОшибка открытия файла: %s\n", filename);
        return;
    }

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
                {
                    c = fgetc(fp);
                }

                printf("Ошибка в строке %d: слишком длинная запись.\n",
                    line_number);
                continue;
            }
        }

        if (sscanf(line, " %lf %c", &x, &extra) != 1)
        {
            printf("Ошибка в строке %d: некорректная запись.\n",
                line_number);
            continue;
        }

        if (x >= 1.0 && x <= 8.0)
        {
            printf("X = %.2f - входит в диапазон [1...8].\n", x);
        }
        else
        {
            printf("X = %.2f - НЕ входит в диапазон [1...8].\n", x);
        }
    }

    if (ferror(fp))
    {
        printf("\nОшибка чтения файла.\n");
    }

    if (line_number == 0)
    {
        printf("Файл пустой.\n");
    }

    fclose(fp);

    printf("\nПроверка завершена.\n");
}

double calc_q(double x)
{
    if (x < 2.0)
        return 3.0 * (x - 2.0) + 10.0;
    else if (x <= 5.0)
        return 2.0 * sqrt(x - 1.5) + 45.0;
    else
        return (x - 5.0) * (x - 5.0) + 55.0;
}

int proverca_Q(double Q)
{
    return (Q > UCL) ? 1 : 0;
}

void print_result(double x, double Q, int state)
{
    printf("X = %.2f   |   Q = %.2f   |   Состояние: ", x, Q);

    if (state == 0)
        printf("НОРМАЛЬНЫЙ Q\n\n");
    else
        printf("ПРЕВЫШЕНО ЗНАЧЕНИЕ Q\n\n");
}
