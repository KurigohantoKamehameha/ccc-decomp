#include "game/actor_funcs.h"

extern "C" {
void *memset(void *, int, unsigned int);
}

void Actor_ClearButtons(Actor *actor)
{
    memset(actor->buttons, 0, 0x1C);
}
