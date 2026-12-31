#include "game/ref.h"

struct Table { int f0; REF(void) utf; int f8; unsigned count; };
extern int func_089866D0(void *, unsigned, int);
extern int func_089865BC(void *, unsigned, int);
extern int func_0898118C(void *, void *, int);

int func_08982334(struct Table *table, void *out, int id, void *toc)
{
    unsigned low = 0;
    unsigned high = table->count;
    unsigned middle;
    int value;
    while (1) {
        middle = (low + high) >> 1;
        value = func_089866D0(table->utf, middle, 0);
        if (value == id)
            break;
        if (low >= high)
            return 0;
        if (value > id) {
            if (middle != 0) {
                if (middle == low)
                    return 0;
                middle--;
            }
            high = middle;
        } else {
            low = middle + 1;
        }
    }
    return func_0898118C(toc, out, func_089865BC(table->utf, middle, 1)) != 0;
}
