#include "game/actor_funcs.h"

extern "C" {
void Shadow_EndDraw(void *arg);
}

void ActorMgr_EndShadows(void *arg)
{
    Shadow_EndDraw(arg);
}
