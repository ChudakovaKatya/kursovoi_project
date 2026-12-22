#ifndef STATS_H
#define STATS_H

/**
 * @brief ¬ариант 35: дл€ Q[1..22] вычислить медиану и среднее значение.
 */
#define STATS_N 22

 /**
  * @brief Ќакопитель значений Q дл€ статистического анализа.
  */
typedef struct {
    double q[STATS_N];  
    int count;         
} StatsAccumulator;

/**
 * @brief »нициализирует накопитель.
 * @param acc указатель на накопитель
 */
void stats_init(StatsAccumulator* acc);

/**
 * @brief ƒобавл€ет значение Q в накопитель.
 * @param acc указатель на накопитель
 * @param q значение Q
 * @return 1 Ч добавлено, 0 Ч буфер полон
 */
int stats_add(StatsAccumulator* acc, double q);

/**
 * @brief —реднее арифметическое накопленных Q.
 * @param acc указатель на накопитель
 * @return среднее или 0.0, если данных нет
 */
double stats_mean(const StatsAccumulator* acc);

/**
 * @brief ћедиана накопленных Q.
 * @param acc указатель на накопитель
 * @return медиана или 0.0, если данных нет
 */
double stats_median(const StatsAccumulator* acc);

/**
 * @brief ¬ыводит статистику Q[1..STATS_N] в stdout.
 * @param acc указатель на накопитель
 */
void stats_print(const StatsAccumulator* acc);

#endif /* STATS_H */