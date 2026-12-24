#include "game/save.h"
#include "game/actor_funcs.h"

extern "C" int MyRoom_HasAccessory(void)
{
    int r0 = (int)Actor_FindById(g_Save.playerId);
    if (r0 == 0) {
        return 0;
    }
    int r1 = Actor_HasAccessory((Actor *)r0);
    return r1;
}
