#include "game/ref.h"

struct Pool { int unit, count, used, peak; REF(char) items; REF(char) flags; };
extern void func_0898464C(void *, int, int);

void *func_08984E18(struct Pool *pool, int *size)
{
    int i;
    char *item;
    if (size != 0)
        *size = -1;
    for (i = 0; i < pool->count; i++) {
        if (pool->flags[i] == 0) {
            pool->flags[i] = 1;
            break;
        }
    }
    if (i == pool->count)
        return 0;
    item = pool->items + i * pool->unit;
    func_0898464C(item, 0, pool->unit);
    pool->used++;
    if (pool->peak < pool->used)
        pool->peak = pool->used;
    if (size != 0)
        *size = pool->unit;
    return item;
}
