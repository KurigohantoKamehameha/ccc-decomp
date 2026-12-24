#include "game/day_end.h"

extern "C" char D_089BBBE0[];
extern "C" int DayEnd_SetState(void *, void *, int);

extern "C" void DayEnd_StartOpen(DayEnd *p0)
{
    if (!(p0->step != 0)) {
        DayEnd_SetState(((char *)p0 + 176), (&D_089BBBE0), 0);
    }
    return;
}
