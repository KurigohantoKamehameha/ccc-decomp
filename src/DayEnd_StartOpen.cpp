#include "game/screen_state.h"
#include "game/day_end.h"
#include "game/day_end_funcs.h"

extern "C" const ScreenStateFunc D_089BBBE0;

void DayEnd_StartOpen(DayEnd *dayEnd)
{
    if (!(dayEnd->step != 0)) {
        DayEnd_SetState((ScreenState *)((char *)dayEnd + 176), D_089BBBE0, 0);
    }
    return;
}
