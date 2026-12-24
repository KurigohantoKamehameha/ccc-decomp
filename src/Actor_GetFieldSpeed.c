#include "game/save.h"
#include "game/actor_funcs.h"
int FieldStatus_GetFlags(void);
int Actor_GetFieldSpeed(Actor *actor)
{
    if (g_GameState.flags & 0x40) {
        if (actor->kind == 0 || actor->kind == 1) {
            if (FieldStatus_GetFlags() & 2) return 0x180;
        }
    }
    return 0x100;
}
