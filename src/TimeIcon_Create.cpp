#include "game/funcs.h"
#include "game/time_icon.h"
extern "C" struct TimeIcon *g_TimeIcon;
extern "C" void TimeIcon_Ctor(struct TimeIcon *);

extern "C" bool TimeIcon_Create(void)
{
    if (!g_TimeIcon) {
        struct TimeIcon *r = 0;
        struct TimeIcon *p = (struct TimeIcon *)Mem_New(0x1A0);
        if (p) {
            TimeIcon_Ctor(p);
            r = p;
        }
        g_TimeIcon = r;
    }
    return g_TimeIcon != 0;
}
