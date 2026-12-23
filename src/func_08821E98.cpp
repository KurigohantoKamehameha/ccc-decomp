#include "game/actor.h"

extern "C" Actor *Actor_FindByKind(int);

extern "C" {

int func_08826B4C(Actor *);
inline int Dead(Actor *a) { return a->flags & 0x80; }
int func_08821E98(void)
{
    Actor *a = Actor_FindByKind(0);
    if (a && Dead(a))
        return 1;
    a = Actor_FindByKind(1);
    if (a && (Dead(a) || func_08826B4C(a) <= 0))
        return 1;
    return 0;
}
}
