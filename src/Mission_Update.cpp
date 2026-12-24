extern "C" {
#include "game/layout.h"
#include "game/mission.h"
#include "game/layout_funcs.h"
#include "game/mission_funcs.h"
}

extern "C" int Mission_IsState(Mission *, const char *);
extern "C" char Mission_UpdateMotion_method[1];

void Mission_Update(Mission *mission)
{
    Mission *m = ((Mission *)&mission->state);
    Mission_CallState(m, mission);
    if (Mission_IsState(m, Mission_UpdateMotion_method))
        Layout_Update(&mission->layout);
    if (mission->finished == 1)
        Mission_Close();
}
