/* Task 12: effect of member order on sizeof */
#include <stdio.h>

struct Original { int id; char name[30]; char meal; int qty; float rate; };
struct OrderA   { char meal; int id; char name[30]; int qty; float rate; };
struct OrderB   { char name[30]; int id; int qty; float rate; char meal; };
struct OrderC   { int id; int qty; float rate; char name[30]; char meal; };

int main(void)
{
    size_t data = 2 * sizeof(int) + sizeof(float) + 30 + 1;
    size_t s[] = { sizeof(struct Original), sizeof(struct OrderA),
                   sizeof(struct OrderB), sizeof(struct OrderC) };
    const char *o[] = { "id,name,meal,qty,rate", "meal,id,name,qty,rate",
                        "name,id,qty,rate,meal", "id,qty,rate,name,meal" };
    for (int i = 0; i < 4; i++)
        printf("%-22s sizeof=%zu padding=%zu\n", o[i], s[i], s[i] - data);
    return 0;
}
