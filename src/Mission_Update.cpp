extern "C" {
#include "game/layout.h"
#include "game/mission.h"
}

extern "C" void Mission_CallState(Mission *, Mission *);
extern "C" int Mission_IsState(Mission *, const char *);
extern "C" char Mission_UpdateMotion_method[1];
extern "C" void Layout_Update(Layout *);
extern "C" void Mission_Close(void);

extern "C" void Mission_Update(Mission *mission)
{
    Mission *m = ((Mission *)&mission->state);
    Mission_CallState(m, mission);
    if (Mission_IsState(m, Mission_UpdateMotion_method))
        Layout_Update(&mission->layout);
    if (mission->finished == 1)
        Mission_Close();
}
