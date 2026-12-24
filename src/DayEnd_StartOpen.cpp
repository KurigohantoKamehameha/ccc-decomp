#include "game/day_end.h"
#include "game/day_end_funcs.h"

extern "C" char D_089BBBE0[];
extern "C" int DayEnd_SetState(void *, void *, int);

void DayEnd_StartOpen(DayEnd *dayEnd)
{
    if (!(dayEnd->step != 0)) {
        DayEnd_SetState(((char *)dayEnd + 176), (&D_089BBBE0), 0);
    }
    return;
}
