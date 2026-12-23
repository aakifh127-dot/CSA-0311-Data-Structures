/* Tasks 1-4: load, list, bill (two layouts) and report sizes.
   Usage: ./q1_mess [file] [-q]     (-q prints only the summary) */
#include <stddef.h>
#include "mess.h"

static const char *name_of(const MealRecord *a, int n, int id)
{
    int i = search_record(a, n, id);
    return i >= 0 ? a[i].name : "?";
}

static void print_records(const MealRecord *a, int n)
{
    printf("\n%-6s %-12s %-4s %3s %8s\n", "ID", "Name", "Meal", "Qty", "Rate");
    for (int i = 0; i < n; i++)
        printf("%-6d %-12s %-4c %3d %8.2f\n",
               a[i].id, a[i].name, a[i].meal, a[i].qty, a[i].rate);
}

static void print_bills(const char *title, const MealRecord *a, int n,
                        const Bill *b, int students, int quiet)
{
    int top = highest_bill(b, students);
    printf("\n%s\n", title);
    if (!quiet)
        for (int i = 0; i < students; i++)
            printf("%-6d %-12s %10.2f\n",
                   b[i].id, name_of(a, n, b[i].id), b[i].total);
    printf("Students: %d\nHighest bill: %s (ID %d) Rs. %.2f\n",
           students, name_of(a, n, b[top].id), b[top].id, b[top].total);
}

static void print_sizes(void)
{
    printf("\nsizeof(char)=%zu int=%zu float=%zu double=%zu MealRecord=%zu\n",
           sizeof(char), sizeof(int), sizeof(float), sizeof(double),
           sizeof(MealRecord));
    printf("offsetof: id=%zu name=%zu meal=%zu qty=%zu rate=%zu\n",
           offsetof(MealRecord, id), offsetof(MealRecord, name),
           offsetof(MealRecord, meal), offsetof(MealRecord, qty),
           offsetof(MealRecord, rate));
}

int main(int argc, char **argv)
{
    const char *path = argc > 1 ? argv[1] : "input/mess.txt";
    int quiet = argc > 2 && strcmp(argv[2], "-q") == 0;
    MealRecord *rec;
    int rejected;
    int n = load_records(path, &rec, &rejected);

    if (n < 0) return 1;
    printf("Records read: %d, lines rejected: %d\n", n, rejected);
    if (n == 0) {
        printf("No valid records; nothing to bill.\n");
        free(rec);
        return 0;
    }
    if (!quiet) print_records(rec, n);

    int   *ids  = malloc(n * sizeof *ids);
    int   *qty  = malloc(n * sizeof *qty);
    float *rate = malloc(n * sizeof *rate);
    Bill  *b1   = malloc(n * sizeof *b1);
    Bill  *b2   = malloc(n * sizeof *b2);
    if (!ids || !qty || !rate || !b1 || !b2) {
        fprintf(stderr, "Out of memory\n");
        return 1;
    }
    for (int i = 0; i < n; i++) {
        ids[i] = rec[i].id; qty[i] = rec[i].qty; rate[i] = rec[i].rate;
    }

    int s1 = bills_aos(rec, n, b1);
    print_bills("--- Bills: array of structures ---", rec, n, b1, s1, quiet);
    int s2 = bills_parallel(ids, qty, rate, n, b2);
    print_bills("--- Bills: parallel arrays ---", rec, n, b2, s2, 1);

    printf("\nBytes: array of structures=%zu, parallel (id,qty,rate)=%zu\n",
           n * sizeof *rec, n * (sizeof *ids + sizeof *qty + sizeof *rate));
    print_sizes();

    free(rec); free(ids); free(qty); free(rate); free(b1); free(b2);
    return 0;
}
