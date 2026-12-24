#include "game/day_end.h"

struct P2 {
    int a, b;
};
extern "C" struct DayEnd *g_DayEnd;
extern "C" struct P2 g_DayEndPos;
extern "C" void *Mem_New(unsigned);
extern "C" void DayEnd_Ctor(struct DayEnd *);

extern "C" bool DayEnd_Open(void)
{
    if (!g_DayEnd) {
        g_DayEndPos.a = 0;
        g_DayEndPos.b = 0;
        struct DayEnd *r = 0;
        struct DayEnd *p = (struct DayEnd *)Mem_New(0xD0);
        if (p) {
            DayEnd_Ctor(p);
            r = p;
        }
        g_DayEnd = r;
    }
    return g_DayEnd != 0;
}
