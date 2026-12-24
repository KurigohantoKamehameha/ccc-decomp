#include "game/vec.h"
#include "game/trail_strip.h"
#include "game/trail_strip_funcs.h"
#include "game/trail_task_funcs.h"
#include "game/save.h"

struct O {
    char pad[0x50];
    TrailStrip strip;
    char pad2[0x270 - 0x50 - sizeof(TrailStrip)];
    Vec3W *target;
};

void TrailTask_Update(void *oArg)
{
    O *o = (O *)oArg;
    if (!(*(int *)&g_GameState))
        TrailStrip_AddPoint(&o->strip, o->target);
}
