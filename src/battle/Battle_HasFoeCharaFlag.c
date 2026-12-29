#include "game/battle.h"
#include "game/chara_flag_funcs.h"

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
