#ifndef PROCESS_H
#define PROCESS_H

#include <stdio.h>
#include "stats.h"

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
 * @brief ¬ычисл€ет показатель Q по кусочно-заданной формуле.
 * @param x входное значение давлени€, бар
 * @return значение Q
 */
double calc_q(double x);

/**
 * @brief  лассифицирует состо€ние измерени€.
 *
 * ¬озвращает STATE_OUT_OF_RANGE, если X вне [x_min; x_max],
 * иначе сравнивает Q с UCL.
 *
 * @param x входное значение давлени€
 * @param q рассчитанный показатель Q
 * @param params параметры контрол€
 * @return одно из состо€ний ProcessState
 */
ProcessState classify_state(double x, double q, ControlParams params);

/**
 * @brief ѕровер€ет превышение верхней контрольной границы.
 * @param q рассчитанный показатель
 * @param ucl верхн€€ контрольна€ граница
 * @return 1 Ч превышено, 0 Ч нет
 */
int check_ucl(double q, double ucl);

/**
 * @brief ќткрывает файл или возвращает stdin, если им€ равно "-".
 * @param filename им€ файла или "-"
 * @return указатель на поток или NULL при ошибке
 */
FILE* open_input(const char* filename);

/**
 * @brief ѕолна€ обработка потока: X -> Q -> контроль + накопление Q.
 * @param fp открытый поток
 * @param params параметры контрол€
 * @param acc накопитель Q (может быть NULL)
 */
void process_full(FILE* fp, ControlParams params, StatsAccumulator* acc);

/**
 * @brief ѕроверка диапазона X без расчЄта Q.
 * @param fp открытый поток
 * @param params параметры контрол€
 */
void check_range(FILE* fp, ControlParams params);

#endif /* PROCESS_H */