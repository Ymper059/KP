#ifndef PROCESS_H
#define PROCESS_H

#include <stdio.h>

#define X_MIN        40.0
#define X_MAX        130.0
#define X_LOG_LIMIT  63.0
#define DEF_NORM_LOW  65.0
#define DEF_NORM_HIGH 100.0

enum state { STATE_LOW, STATE_NORMAL, STATE_HIGH, STATE_ERROR };

/**
 * @brief Вычисляет показатель качества Q по температуре X.
 * @param x Температура, °C.
 * @return Значение Q или NAN при недопустимом X.
 */
double calc_quality(double x);

/**
 * @brief Определяет состояние по границам нормы.
 * @param x Температура, °C.
 * @param low Нижняя граница нормы.
 * @param high Верхняя граница нормы.
 * @return STATE_LOW / STATE_NORMAL / STATE_HIGH, STATE_ERROR при недопустимом X.
 */
enum state check_state(double x, double low, double high);

/**
 * @brief Читает одно число из потока.
 * @param f Входной поток (файл или stdin).
 * @param x Куда записать значение.
 * @return 1 - прочитано, 0 - не число, EOF - конец потока.
 */
int read_x(FILE *f, double *x);

/**
 * @brief Проверяет, что X лежит в допустимом диапазоне.
 * @param x Температура, °C.
 * @return 1 - допустимо, 0 - нет.
 */
int is_valid_x(double x);

/**
 * @brief Выводит результат обработки одного измерения в stdout.
 * @param x Температура.
 * @param q Показатель качества.
 * @param st Состояние.
 * @param verbose 1 - с Q, 0 - только состояние.
 */
void print_state(double x, double q, enum state st, int verbose);

#endif
