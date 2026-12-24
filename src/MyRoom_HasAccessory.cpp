#include "game/save.h"
#include "game/actor_funcs.h"
#include "game/my_room_funcs.h"

int MyRoom_HasAccessory(MyRoom *myRoom)
{
    int r0 = (int)Actor_FindById(g_Save.playerId);
    if (r0 == 0) {
        return 0;
    }
    int r1 = Actor_HasAccessory((Actor *)r0);
    return r1;
}
