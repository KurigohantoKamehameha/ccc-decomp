#include "game/actor_funcs.h"

extern "C" {
void Shadow_BeginDraw(void *arg);
}

void ActorMgr_BeginShadows(void *arg)
{
    Shadow_BeginDraw(arg);
}
