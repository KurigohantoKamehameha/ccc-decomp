#include "game/battle_funcs.h"

struct S {
    char pad[0x34];
    unsigned char v;
};

void Battle_RequestDelete(void *sArg)
{
    S *s = (S *)sArg;
    s->v = 1;
}
