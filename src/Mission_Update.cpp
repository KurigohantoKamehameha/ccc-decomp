#include "game/screen_state.h"
extern "C" {
#include "game/layout.h"
#include "game/mission.h"
#include "game/layout_funcs.h"
#include "game/mission_funcs.h"
}

extern "C" const ScreenStateFunc Mission_UpdateMotion_method;

void Mission_Update(Mission *mission)
{
    Mission *m = ((Mission *)&mission->state);
    Mission_CallState(m, mission);
    if (Mission_IsState((ScreenState *)m, Mission_UpdateMotion_method))
        Layout_Update(&mission->layout);
    if (mission->finished == 1)
        Mission_Close();
}
