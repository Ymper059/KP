#include <math.h>
#include "process.h"

#define A1 3.0
#define S1 2.0
#define B1 10.0
#define A2 2.0
#define C2 82.5
#define B2 48.0
#define A3 5.0
#define S3 1.0
#define B3 58.0

double calc_quality(double x)
{
    if (!is_valid_x(x)) {
        return NAN;
    }
    if (x < DEF_NORM_LOW) {
        return A1 * log(x - DEF_NORM_LOW + S1) + B1;
    }
    if (x <= DEF_NORM_HIGH) {
        return A2 * (x - C2) + B2;
    }
    return A3 * sqrt(x - DEF_NORM_HIGH + S3) + B3;
}

enum state check_state(double x, double low, double high)
{
    if (!is_valid_x(x)) {
        return STATE_ERROR;
    }
    if (x < low) {
        return STATE_LOW;
    }
    if (x <= high) {
        return STATE_NORMAL;
    }
    return STATE_HIGH;
}

int read_x(FILE *f, double *x)
{
    return fscanf(f, "%lf", x);
}

int is_valid_x(double x)
{
    return x > X_LOG_LIMIT && x <= X_MAX;
}

void print_state(double x, double q, enum state st, int verbose)
{
    const char *text;

    switch (st) {
    case STATE_LOW:    text = "температура ниже нормы"; break;
    case STATE_NORMAL: text = "температура в норме";    break;
    case STATE_HIGH:   text = "температура выше нормы"; break;
    default:           text = "ошибка данных";          break;
    }
    if (verbose) {
        printf("X = %.2f, Q = %.2f, состояние: %s\n", x, q, text);
    } else {
        printf("X = %.2f, состояние: %s\n", x, text);
    }
}
