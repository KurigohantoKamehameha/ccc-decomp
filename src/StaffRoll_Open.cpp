#include "game/staff_roll.h"
#include "game/mem_funcs.h"
#include "game/staff_roll_funcs.h"

extern "C" struct StaffRoll *g_StaffRoll;
extern "C" void StaffRoll_Ctor(struct StaffRoll *);

bool StaffRoll_Open(void)
{
    if (!g_StaffRoll) {
        struct StaffRoll *r = 0;
        struct StaffRoll *p = (struct StaffRoll *)Mem_New(0x150);
        if (p) {
            StaffRoll_Ctor(p);
            r = p;
        }
        g_StaffRoll = r;
    }
    return g_StaffRoll != 0;
}
