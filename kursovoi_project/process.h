#ifndef PROCESS_H
#define PROCESS_H

#include <stdio.h>

/**
 * @brief Параметры контроля.
 *
 * Хранит верхнюю контрольную границу и допустимый диапазон X.
 * Передаётся в функции по значению.
 */
typedef struct {
    double ucl;    /**< верхняя контрольная граница */
    double x_min;  /**< нижняя граница диапазона X */
    double x_max;  /**< верхняя граница диапазона X */
} ControlParams;

/**
 * @brief Состояние обработки одного измерения.
 */
typedef enum {
    STATE_OK = 0,          /**< Q в норме */
    STATE_UCL_EXCEEDED,    /**< Q превышает UCL */
    STATE_OUT_OF_RANGE     /**< X вне допустимого диапазона */
} ProcessState;

/**
 * @brief Вычисляет показатель Q по кусочно-заданной формуле.
 * @param x входное значение давления, бар
 * @return значение Q
 */
double calc_q(double x);

/**
 * @brief Проверяет превышение верхней контрольной границы.
 * @param q рассчитанный показатель
 * @param params параметры контроля
 * @return STATE_OK или STATE_UCL_EXCEEDED
 */
ProcessState check_ucl(double q, ControlParams params);

/**
 * @brief Разбирает одну строку файла.
 * @param line строка для разбора
 * @param x выходной параметр — считанное значение X
 * @return 1 при успехе, 0 при ошибке
 */
int parse_line(const char* line, double* x);

/**
 * @brief Обрабатывает входной поток: читает X, вычисляет Q, выводит состояние.
 * @param fp открытый поток (файл или stdin)
 * @param params параметры контроля
 */
void process_file(FILE* fp, ControlParams params);

/**
 * @brief Проверяет диапазон значений X из потока.
 * @param fp открытый поток (файл или stdin)
 * @param params параметры контроля
 */
void check_file_range(FILE* fp, ControlParams params);

/**
 * @brief Открывает файл или возвращает stdin, если имя равно "-".
 * @param filename имя файла или "-"
 * @return указатель на поток или NULL при ошибке
 */
FILE* open_input(const char* filename);

#endif /* PROCESS_H */