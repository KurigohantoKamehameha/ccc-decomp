#include "game/layout.h"
#include "game/mission.h"
#include "game/layout_funcs.h"
#include "game/mem_funcs.h"
#include "game/mission_funcs.h"
#include "game/mission_state_funcs.h"
#include "game/task_funcs.h"
extern "C" char Mission_vtable[1];

void Mission_Dtor(Mission *mission, int f)
{
    if (mission) {
        mission->vtable = Mission_vtable;
        MissionState_Dtor(((char *)&mission->state), 2);
        Layout_Delete(&mission->layout, 2);
        Task_Dtor((Task *)mission, 0);
        if (f & 1)
            Mem_Free(mission);
    }
}
