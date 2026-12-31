#include "game/ref.h"
#include "game/day_end.h"
#include "game/day_end_funcs.h"
#include "game/mem_funcs.h"

struct P2 {
    int a, b;
};

extern "C" REF(struct DayEnd) g_DayEnd;
extern "C" struct P2 g_DayEndPos;

bool DayEnd_Open(void)
{
    if (!g_DayEnd) {
        g_DayEndPos.a = 0;
        g_DayEndPos.b = 0;
        struct DayEnd *dayEnd = 0;
        struct DayEnd *created = (struct DayEnd *)Mem_New(0xD0);
        if (created) {
            DayEnd_Ctor(created);
            dayEnd = created;
        }
        g_DayEnd = dayEnd;
    }
    return g_DayEnd != 0;
}
