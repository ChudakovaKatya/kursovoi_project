#ifndef PROCESS_H
#define PROCESS_H

#include <stdio.h>

/**
 * @brief ѕараметры контрол€.
 *
 * ’ранит верхнюю контрольную границу и допустимый диапазон X.
 */
typedef struct {
    double ucl;    /**< верхн€€ контрольна€ граница */
    double x_min;  /**< нижн€€ граница диапазона X */
    double x_max;  /**< верхн€€ граница диапазона X */
} ControlParams;

/**
 * @brief —осто€ние обработки одного измерени€.
 */
typedef enum {
    STATE_OK = 0,          /**< Q в норме */
    STATE_UCL_EXCEEDED,    /**< Q превышает UCL */
    STATE_OUT_OF_RANGE     /**< X вне допустимого диапазона */
} ProcessState;

/**
 * @brief –ежим обработки потока.
 */
typedef enum {
    MODE_FULL = 0,         /**< полна€ обработка: X -> Q -> контроль */
    MODE_RANGE_ONLY        /**< только проверка диапазона X */
} ProcessMode;

/**
 * @brief ¬ычисл€ет показатель Q по кусочно-заданной формуле.
 * @param x входное значение давлени€, бар
 * @return значение Q
 */
double calc_q(double x);

/**
 * @brief ѕровер€ет превышение верхней контрольной границы.
 * @param q рассчитанный показатель
 * @param params параметры контрол€
 * @return STATE_OK или STATE_UCL_EXCEEDED
 */
ProcessState check_ucl(double q, ControlParams params);

/**
 * @brief ќбрабатывает входной поток в заданном режиме.
 * @param fp открытый поток (файл или stdin)
 * @param params параметры контрол€
 * @param mode режим обработки (MODE_FULL или MODE_RANGE_ONLY)
 */
void process_stream(FILE* fp, ControlParams params, ProcessMode mode);

/**
 * @brief ќткрывает файл или возвращает stdin, если им€ равно "-".
 * @param filename им€ файла или "-"
 * @return указатель на поток или NULL при ошибке
 */
FILE* open_input(const char* filename);

#endif /* PROCESS_H */