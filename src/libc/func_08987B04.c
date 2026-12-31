#include "game/ref.h"

struct Slot { int index; int data; };
struct Sub { int pad[11]; struct Slot slots[4]; };
struct Set { REF(void) heap; int f04, f08; struct Sub sub; };
extern int func_089870A0(void *, int);
extern int func_089848EC(int, const char *);
extern const char D_08A25CF4[], D_08A25D10[];

void func_08987B04(struct Set *set, int index)
{
    if ((unsigned)index >= 4)
    {
        func_089848EC(0, D_08A25CF4);
        return;
    }
    if (set->sub.slots[index].data == 0)
    {
        func_089848EC(0, D_08A25D10);
        return;
    }
    if (set->heap != 0)
        func_089870A0(set->heap, set->sub.slots[index].data);
    set->sub.slots[index].data = 0;
    set->sub.slots[index].index = -1;
}
