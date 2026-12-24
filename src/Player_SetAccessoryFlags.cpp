#include "game/save.h"
#include "game/actor_funcs.h"
#include "game/player_funcs.h"
extern "C" char s_player[];

void Player_SetAccessoryFlags(int accessoryFlags, int p1)
{
    int result = (int)Actor_FindByName((const char *)(&s_player));
    if (result != 0) {
        Actor_SetAccessoryFlags((Actor *)result, accessoryFlags, p1);
    }
    g_Save.accessoryFlags = accessoryFlags;
    g_Save.accessoryFlags2 = p1;
}
