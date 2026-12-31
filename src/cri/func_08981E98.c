#include "game/ref.h"

struct Table { REF(void) first; REF(void) second; int pad8[3]; unsigned start; int step; REF(long long) firstOffsets; REF(long long) secondOffsets; };
extern int func_08981AB4(int, int) __attribute__((const));
extern unsigned func_089864D0(void *, int, int);
extern unsigned func_089865BC(void *, int, int);

long long func_08981E98(struct Table *table, int firstCount, int secondCount, int align)
{
    long long offset = table->start;
    unsigned short mask = align - 1;
    int inverse = ~mask;
    int step = table->step;
    int isSingle = step == 1;
    long long *offsets = table->firstOffsets, *others;
    int i, start;
    if (offsets != 0 && firstCount != 0 && firstCount >= step - 1) {
        start = func_08981AB4(step, firstCount);
        offset += *(offsets + start / step - isSingle);
    } else {
        start = 0;
    }
    for (i = start; i < firstCount; i++)
        offset += (func_089864D0(table->first, i, 1) + mask) & inverse;
    others = table->secondOffsets;
    if (others != 0 && secondCount != 0 && secondCount >= table->step - 1) {
        start = func_08981AB4(table->step, secondCount);
        offset += *(others + start / table->step - isSingle);
    } else {
        start = 0;
    }
    for (i = start; i < secondCount; i++)
        offset += (func_089865BC(table->second, i, 1) + mask) & inverse;
    return offset;
}
