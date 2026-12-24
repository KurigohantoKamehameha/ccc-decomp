#include "game/actor_funcs.h"
#include "game/libc_funcs.h"

void Actor_ClearButtons(Actor *actor)
{
    memset(actor->buttons, 0, 0x1C);
}
