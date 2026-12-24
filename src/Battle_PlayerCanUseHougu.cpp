#include "game/battle_funcs.h"
#include "game/player_globals.h"

extern "C" {
struct P {
    int f0;
};

struct Sub {
    struct P *p;
};

struct O {
    char p[0x54];
    int flags;
    char q[0xF4 - 0x58];
    struct Sub units;
};

int Chara_GetSkill(int, int, int, void *);

unsigned char Battle_PlayerCanUseHougu(void *oArg)
{
    O *o = (O *)oArg;
    int r;
    g_PlayerHouguStarted = 0;
    r = 0;
    if (o->flags & 0x2000) {
        struct Sub *s = &o->units;
        if (Chara_GetSkill(s->p->f0, 10, 1, 0) != -1)
            r = 1;
    }
    return r;
}
}
