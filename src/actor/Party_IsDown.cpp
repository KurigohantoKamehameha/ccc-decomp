#include "game/actor_funcs.h"
#include "game/chara_funcs.h"
#include "game/party_funcs.h"

extern "C" {
inline int Dead(Actor *a)
{
    return a->flags & ACTOR_DEFEATED;
}

int Party_IsDown(void)
{
    Actor *a = Actor_FindByKind(0);
    if (a && Dead(a))
        return 1;
    a = Actor_FindByKind(1);
    if (a && (Dead(a) || Chara_GetHp(a) <= 0))
        return 1;
    return 0;
}
}
