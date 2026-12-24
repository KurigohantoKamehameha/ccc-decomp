#include "game/actor_funcs.h"
#include "game/shadow_funcs.h"

void ActorMgr_EndShadows(void *arg)
{
    Shadow_EndDraw(arg);
}
