/* Task 8: insert, search and delete on the MealRecord array */
#include "mess.h"
#define CAP 8

static void show(const char *label, const MealRecord *a, int n)
{
    printf("%-14s:", label);
    for (int i = 0; i < n; i++) printf(" %d", a[i].id);
    printf("   (n = %d)\n", n);
}

int main(void)
{
    MealRecord a[CAP] = {
        {101, "Arun",  'B', 1, 30}, {102, "Bala",  'L', 1, 60},
        {104, "Divya", 'D', 2, 50}
    };
    MealRecord r = {103, "Charu", 'L', 1, 60};
    int n = 3;

    show("Start", a, n);
    if (insert_record(a, &n, CAP, 2, r)) show("Insert 103", a, n);
    printf("Search 104    : index %d\n", search_record(a, n, 104));
    printf("Search 999    : index %d (not found)\n", search_record(a, n, 999));
    if (delete_record(a, &n, search_record(a, n, 102))) show("Delete 102", a, n);
    if (!delete_record(a, &n, search_record(a, n, 999)))
        printf("Delete 999    : refused, no such record\n");
    return 0;
}
