#include "game/actor_funcs.h"
#include "game/actor_flag_groups.h"

extern "C" {
void __vec_delete(void *array, int count, int size, void (*destroy)(Actor *, unsigned int), int, int);
}

void ActorMgr_DestroyActors(void)
{
    __vec_delete(g_ActorMgr, 4, sizeof(Actor), Actor_Dtor, 0, 0);
}
