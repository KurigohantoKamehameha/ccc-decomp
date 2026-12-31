#include "game/ref.h"

struct Tables { REF(void) files; REF(void) extras; int pad[3]; int base; };
extern unsigned short func_089864D0(void *, int, int);
extern unsigned func_089865BC(void *, int, int);

unsigned long long func_08981B14(struct Tables *tables, int fileCount, int extraCount, int align)
{
    unsigned long long total = 0;
    unsigned mask = (unsigned short)(align - 1);
    unsigned keep = ~mask;
    int i;
    total = (unsigned)tables->base;
    for (i = 0; i < fileCount; i++)
        total += (func_089864D0(tables->files, i, 1) + mask) & keep;
    for (i = 0; i < extraCount; i++)
        total += (func_089865BC(tables->extras, i, 1) + mask) & keep;
    return total;
}
