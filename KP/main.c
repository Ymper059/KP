#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "process.h"
#include "stats.h"

static double q_buf[N_MEAS];
static int q_cnt = 0;

static int read_choice(void)
{
    char buf[64];
    if (!fgets(buf, sizeof buf, stdin)) {
        return 0;
    }
    return atoi(buf);
}

static int read_double(const char *prompt, double *v)
{
    char buf[64];
    char *end;

    printf("%s", prompt);
    if (!fgets(buf, sizeof buf, stdin)) {
        return 0;
    }
    *v = strtod(buf, &end);
    return end != buf;
}

static int ask_source(char *name, size_t n)
{
    printf("Имя файла (пусто или '-' = stdin): ");
    if (!fgets(name, (int)n, stdin)) {
        return 0;
    }
    name[strcspn(name, "\r\n")] = '\0';
    return 1;
}

static int process_stream(FILE *f, double low, double high, int verbose)
{
    double x, q;
    enum state st;
    int r, count = 0;

    while ((r = read_x(f, &x)) == 1) {
        count++;
        if (!is_valid_x(x)) {
            fprintf(stderr, "Ошибка: запись %d: X=%.2f вне диапазона (%.0f; %.0f]\n",
                    count, x, X_LOG_LIMIT, X_MAX);
            continue;
        }
        q = calc_quality(x);
        if (q_cnt < N_MEAS) {
            q_buf[q_cnt++] = q;
        } else if (q_cnt == N_MEAS) {
            fprintf(stderr, "Предупреждение: накоплено %d значений Q, остальные не сохраняются\n", N_MEAS);
            q_cnt++;
        }
        st = check_state(x, low, high);
        print_state(x, q, st, verbose);
    }
    if (r == 0) {
        fprintf(stderr, "Ошибка: в данных встретилось не число (запись %d)\n", count + 1);
        return 0;
    }
    if (count == 0) {
        fprintf(stderr, "Ошибка: нет ни одной записи\n");
        return 0;
    }
    printf("Обработано записей: %d\n", count);
    return 1;
}

static void show_stats(void)
{
    int n = q_cnt > N_MEAS ? N_MEAS : q_cnt;
    int len = STAT_TO - STAT_FROM + 1;
    const double *seg;
    double peak;

    if (n == 0) {
        fprintf(stderr, "Ошибка: нет накопленных значений Q (сначала обработайте данные)\n");
        return;
    }
    if (n < STAT_TO) {
        fprintf(stderr, "Ошибка: для анализа Q[%d..%d] нужно минимум %d значений, накоплено: %d\n",
                STAT_FROM, STAT_TO, STAT_TO, n);
        return;
    }
    seg = &q_buf[STAT_FROM - 1];
    printf("Статистика по Q[%d..%d] (накоплено значений: %d)\n", STAT_FROM, STAT_TO, n);
    printf("Число локальных максимумов: %d\n", count_local_max(seg, len));
    if (max_peak(seg, len, &peak)) {
        printf("Максимальный пик: %.2f\n", peak);
    } else {
        printf("Максимальный пик: нет (локальных максимумов не найдено)\n");
    }
}

static void run(double low, double high, int verbose)
{
    char name[260];
    FILE *f;

    if (!ask_source(name, sizeof name)) {
        return;
    }
    q_cnt = 0;
    if (name[0] == '\0' || strcmp(name, "-") == 0) {
        printf("Вводите числа, конец ввода - Ctrl+Z (Windows) / Ctrl+D\n");
        process_stream(stdin, low, high, verbose);
        clearerr(stdin);
        return;
    }
    f = fopen(name, "r");
    if (f == NULL) {
        fprintf(stderr, "Ошибка: не удалось открыть файл '%s'\n", name);
        return;
    }
    process_stream(f, low, high, verbose);
    fclose(f);
}

int main(void)
{
    double low = DEF_NORM_LOW, high = DEF_NORM_HIGH, v;
    int verbose = 1, choice;

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    setlocale(LC_ALL, "");

    printf("Программа мониторинга температуры реактора.\n");
    printf("Вычисляет показатель качества Q и состояние по ряду измерений X.\n");

    for (;;) {
        printf("\n1. Обработать данные (файл / stdin)\n"
               "2. Границы нормы (сейчас %.1f .. %.1f)\n"
               "3. Режим вывода (сейчас: %s)\n"
               "4. Статистика по накопленным Q\n"
               "0. Выход\n> ",
               low, high, verbose ? "подробно с Q" : "только состояние");
        choice = read_choice();
        if (choice == 0) {
            break;
        } else if (choice == 1) {
            run(low, high, verbose);
        } else if (choice == 2) {
            double l, h;
            if (read_double("Нижняя граница: ", &l) && read_double("Верхняя граница: ", &h) && l < h) {
                low = l;
                high = h;
            } else {
                fprintf(stderr, "Ошибка: некорректные границы\n");
            }
        } else if (choice == 3) {
            if (read_double("1 - подробно, 0 - только состояние: ", &v)) {
                verbose = (v != 0.0);
            }
        } else if (choice == 4) {
            show_stats();
        } else {
            fprintf(stderr, "Ошибка: неизвестный пункт меню\n");
        }
    }
    return EXIT_SUCCESS;
}
