#include "game/vec.h"
#include "game/trail_strip.h"

struct O {
    char pad[0x50];
    TrailStrip strip;
    char pad2[0x270 - 0x50 - sizeof(TrailStrip)];
    Vec3W *target;
};

extern "C" int g_GameState;
extern "C" void TrailStrip_AddPoint(TrailStrip *, const Vec3W *);

extern "C" void TrailTask_Update(void *oArg)
{
    O *o = (O *)oArg;
    if (!g_GameState)
        TrailStrip_AddPoint(&o->strip, o->target);
}
