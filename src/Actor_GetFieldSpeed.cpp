#include "game/save.h"
#include "game/actor_funcs.h"
#include "game/game_flags.h"
#include "game/field_status_funcs.h"

extern "C" {
int Actor_GetFieldSpeed(Actor *actor)
{
    if (g_GameState.flags & GAME_DUNGEON) {
        if (actor->kind == 0 || actor->kind == 1) {
            if (FieldStatus_GetFlags() & 2)
                return 0x180;
        }
    }
    return 0x100;
}
}
