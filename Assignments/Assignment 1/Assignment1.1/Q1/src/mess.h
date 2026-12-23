/* Hostel Mess Billing: shared types and functions (CSA03, Assignment 1, Q1) */
#ifndef MESS_H
#define MESS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int   id;        /* student ID            */
    char  name[30];  /* up to 29 chars + '\0' */
    char  meal;      /* 'B', 'L' or 'D'       */
    int   qty;       /* number of plates      */
    float rate;      /* price of one plate    */
} MealRecord;

typedef struct {     /* one line of the bill summary */
    int    id;
    double total;
} Bill;

/* Check one line. Returns NULL if valid, else the reason for rejection. */
static inline const char *parse_line(const char *line, MealRecord *r)
{
    char name[64], meal[4], extra[2];
    int id, qty;
    float rate;
    int n = sscanf(line, "%d %63s %3s %d %f %1s",
                   &id, name, meal, &qty, &rate, extra);

    if (n != 5)                      return "expected 5 fields: id name meal qty rate";
    if (id <= 0)                     return "ID must be positive";
    if (strlen(name) >= sizeof r->name) return "name longer than 29 characters";
    if (strlen(meal) != 1 || !strchr("BLD", meal[0]))
                                     return "meal must be B, L or D";
    if (qty <= 0)                    return "quantity must be greater than 0";
    if (!(rate > 0))                 return "rate must be greater than 0";

    r->id = id;
    strcpy(r->name, name);
    r->meal = meal[0];
    r->qty = qty;
    r->rate = rate;
    return NULL;
}

/* Task 1: read the file into a growing array of structures.
   Returns the number of records, or -1 if the file cannot be used. */
static inline int load_records(const char *path, MealRecord **out, int *rejected)
{
    FILE *fp = fopen(path, "r");
    char line[256];
    int count = 0, cap = 0, lineno = 0;

    *out = NULL;
    *rejected = 0;
    if (!fp) { perror(path); return -1; }

    while (fgets(line, sizeof line, fp)) {
        MealRecord r;
        const char *why;
        lineno++;

        if (!strchr(line, '\n') && !feof(fp)) {   /* over-long line */
            int c;
            while ((c = fgetc(fp)) != '\n' && c != EOF) { }
            why = "line too long";
        } else {
            why = parse_line(line, &r);
        }
        if (why) {
            printf("Line %d rejected: %s\n", lineno, why);
            (*rejected)++;
            continue;
        }
        if (count == cap) {                       /* grow the array */
            int newcap = cap ? cap * 2 : 16;
            MealRecord *tmp = realloc(*out, newcap * sizeof **out);
            if (!tmp) {
                fprintf(stderr, "Out of memory\n");
                free(*out); *out = NULL; fclose(fp);
                return -1;
            }
            *out = tmp;
            cap = newcap;
        }
        (*out)[count++] = r;
    }
    fclose(fp);
    return count;
}

/* Find the student in the bill table (or add them) and add the amount. */
static inline void add_to_bill(Bill *bills, int *students, int id, double amount)
{
    int i = 0;
    while (i < *students && bills[i].id != id) i++;
    if (i == *students) {
        bills[i].id = id;
        bills[i].total = 0.0;
        (*students)++;
    }
    bills[i].total += amount;
}

/* Task 2: bill computation for the array of structures */
static inline int bills_aos(const MealRecord *a, int n, Bill *bills)
{
    int students = 0;
    for (int i = 0; i < n; i++)
        add_to_bill(bills, &students, a[i].id, (double)a[i].qty * a[i].rate);
    return students;
}

/* Task 3: the same computation for parallel arrays */
static inline int bills_parallel(const int *ids, const int *qty, const float *rate,
                          int n, Bill *bills)
{
    int students = 0;
    for (int i = 0; i < n; i++)
        add_to_bill(bills, &students, ids[i], (double)qty[i] * rate[i]);
    return students;
}

/* Index of the largest bill (requires students > 0) */
static inline int highest_bill(const Bill *bills, int students)
{
    int best = 0;
    for (int i = 1; i < students; i++)
        if (bills[i].total > bills[best].total) best = i;
    return best;
}

/* ---- Task 8: operations on the MealRecord array ---- */
static inline int search_record(const MealRecord *a, int n, int id)
{
    for (int i = 0; i < n; i++)
        if (a[i].id == id) return i;
    return -1;
}

static inline int insert_record(MealRecord *a, int *n, int cap, int pos, MealRecord r)
{
    if (*n >= cap || pos < 0 || pos > *n) return 0;
    memmove(&a[pos + 1], &a[pos], (*n - pos) * sizeof a[0]);
    a[pos] = r;
    (*n)++;
    return 1;
}

static inline int delete_record(MealRecord *a, int *n, int pos)
{
    if (pos < 0 || pos >= *n) return 0;
    memmove(&a[pos], &a[pos + 1], (*n - pos - 1) * sizeof a[0]);
    (*n)--;
    return 1;
}
#endif
