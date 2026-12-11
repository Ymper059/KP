#ifndef PROCESS_H
#define PROCESS_H

#include <stdio.h>

#define X_MIN        40.0
#define X_MAX        130.0
#define X_LOG_LIMIT  63.0
#define DEF_NORM_LOW  65.0
#define DEF_NORM_HIGH 100.0

enum state { STATE_LOW, STATE_NORMAL, STATE_HIGH, STATE_ERROR };


double calc_quality(double x);

enum state check_state(double x, double low, double high);


int read_x(FILE *f, double *x);

int is_valid_x(double x);

void print_state(double x, double q, enum state st, int verbose);

#endif
