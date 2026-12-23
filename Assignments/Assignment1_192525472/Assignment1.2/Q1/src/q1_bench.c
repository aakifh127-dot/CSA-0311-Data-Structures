/* Task 11: time both layouts with clock(), averaged over RUNS runs */
#include <time.h>
#include "mess.h"
#define RUNS 10
#define STUDENTS 200

static volatile double sink;   /* stops the compiler removing the work */

static double sum_aos(const MealRecord *a, int n)
{
    double s = 0;
    for (int i = 0; i < n; i++) s += (double)a[i].qty * a[i].rate;
    return s;
}

static double sum_par(const int *q, const float *r, int n)
{
    double s = 0;
    for (int i = 0; i < n; i++) s += (double)q[i] * r[i];
    return s;
}

/* Average milliseconds for one execution of stmt */
#define TIME(ms, reps, stmt) do {                                   \
    double total_ = 0;                                              \
    for (int run_ = 0; run_ < RUNS; run_++) {                       \
        clock_t t0_ = clock();                                      \
        for (int k_ = 0; k_ < (reps); k_++) { stmt; }               \
        total_ += (double)(clock() - t0_) / CLOCKS_PER_SEC;         \
    }                                                               \
    (ms) = total_ * 1000.0 / (RUNS * (double)(reps));               \
} while (0)

int main(void)
{
    const int sizes[] = {1000, 10000, 100000};
    printf("records,full_aos_ms,full_parallel_ms,sum_aos_ms,sum_parallel_ms\n");
    for (int t = 0; t < 3; t++) {
        int n = sizes[t], reps = 20000000 / n;
        MealRecord *a = calloc(n, sizeof *a);
        int *ids = malloc(n * sizeof *ids), *qty = malloc(n * sizeof *qty);
        float *rate = malloc(n * sizeof *rate);
        Bill b[STUDENTS];
        if (!a || !ids || !qty || !rate) return 1;

        srand(42);                       /* same data on every run */
        for (int i = 0; i < n; i++) {
            a[i].id = ids[i] = 1001 + rand() % STUDENTS;
            a[i].qty = qty[i] = 1 + rand() % 3;
            a[i].rate = rate[i] = 30.0f + 10 * (rand() % 4);
            strcpy(a[i].name, "Student");
            a[i].meal = 'L';
        }
        double f1, f2, s1, s2;
        TIME(f1, reps / 100 + 1, sink = b[bills_aos(a, n, b) - 1].total);
        TIME(f2, reps / 100 + 1,
             sink = b[bills_parallel(ids, qty, rate, n, b) - 1].total);
        TIME(s1, reps, a[k_ % n].qty ^= 0; sink = sum_aos(a, n));
        TIME(s2, reps, qty[k_ % n] ^= 0; sink = sum_par(qty, rate, n));
        printf("%d,%.5f,%.5f,%.5f,%.5f\n", n, f1, f2, s1, s2);
        free(a); free(ids); free(qty); free(rate);
    }
    return 0;
}
