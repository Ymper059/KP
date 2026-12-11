#include <stddef.h>
#include "stats.h"

/**
 * @brief Проверяет, является ли a[i] внутренним локальным максимумом.
 * @param a Участок массива.
 * @param i Индекс проверяемого элемента (1 .. len-2).
 * @return 1 - да, 0 - нет.
 */
static int is_peak(const double *a, int i)
{
    return a[i] > a[i - 1] && a[i] > a[i + 1];
}

int count_local_max(const double *a, int len)
{
    int i, cnt = 0;

    if (a == NULL || len < 3) {
        return 0;
    }
    for (i = 1; i < len - 1; i++) {
        if (is_peak(a, i)) {
            cnt++;
        }
    }
    return cnt;
}

int max_peak(const double *a, int len, double *peak)
{
    int i, found = 0;
    double best = 0.0;

    if (a == NULL || peak == NULL || len < 3) {
        return 0;
    }
    for (i = 1; i < len - 1; i++) {
        if (is_peak(a, i) && (!found || a[i] > best)) {
            best = a[i];
            found = 1;
        }
    }
    if (found) {
        *peak = best;
    }
    return found;
}
