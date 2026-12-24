#include "game/staff_roll.h"
#include "game/state_of.h"
#include "game/staff_roll_funcs.h"

void StaffRoll_SetParam(void *state, const StaffRollParams *staffRollParams)
{
    if (*staffRollParams != ((StateOf<StaffRollParams> *)state)->params) {
        StaffRollParams *params = &((StateOf<StaffRollParams> *)state)->params;
        signed char f0 = staffRollParams->f0;
        signed char finished = staffRollParams->finished;
        params->f0 = f0;
        params->finished = finished;
    }
}
