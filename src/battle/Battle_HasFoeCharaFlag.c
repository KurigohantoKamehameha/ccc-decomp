#include "game/battle.h"

struct X {
    int a;
    int flags;
};

struct Y {
    char p[0x18];
    int kind;
};

struct Sub {
    int a;
    struct Y *foe;
};

struct X *CharaFlag_Find(int);

int Battle_HasFoeCharaFlag(struct Battle *battle)
{
    struct Sub *s = ((struct Sub *)&battle->units);
    struct X *x;
    if (!s->foe)
        return 0;
    x = CharaFlag_Find(s->foe->kind);
    if (!x)
        return 0;
    if (x->flags & 1)
        return 1;
    return 0;
}
