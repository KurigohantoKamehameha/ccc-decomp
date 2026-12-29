#include "game/actor_funcs.h"
#include "game/chara_funcs.h"
#include "game/party_funcs.h"

extern "C" {
inline int Dead(Actor *actor)
{
    return actor->flags & ACTOR_DEFEATED;
}

int Party_IsDown(void)
{
    Actor *actor = Actor_FindByKind(0);
    if (actor && Dead(actor))
        return 1;
    actor = Actor_FindByKind(1);
    if (actor && (Dead(actor) || Chara_GetHp(actor) <= 0))
        return 1;
    return 0;
}
}
