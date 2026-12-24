#include "game/actor.h"

extern "C" Actor *Actor_FindByKind(int);

extern "C" {

int Chara_GetHp(Actor *);
inline int Dead(Actor *a) { return a->flags & ACTOR_DEFEATED; }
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
