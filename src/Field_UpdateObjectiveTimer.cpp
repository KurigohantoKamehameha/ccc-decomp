#include "game/field_funcs.h"
#include "game/objective_timer_funcs.h"

void Field_UpdateObjectiveTimer(void)
{
    int r0 = Field_HasFlag(0x1);
    if (r0 == 0) {
        return;
    }
    ObjectiveTimer_Update();
    return;
}
