#include "game/funcs.h"
#include "game/layout.h"
#include "game/mission.h"
extern "C" char Mission_vtable[1];
extern "C" void MissionState_Dtor(void *, int);

extern "C" void Mission_Dtor(struct Mission *mission, int f)
{
    if (mission) {
        mission->vtable = Mission_vtable;
        MissionState_Dtor(((char *)&mission->state), 2);
        Layout_Delete((int)(&mission->layout), 2);
        Task_Dtor(mission, 0);
        if (f & 1)
            Mem_Free(mission);
    }
}
