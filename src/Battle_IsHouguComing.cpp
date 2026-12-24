#include "game/funcs.h"
#include "game/protos.h"
#include "game/battle.h"

extern "C" {
typedef struct BUnit {
    char p[0x18];
    int kind;
} BUnit;

typedef struct BSide {
    int f0;
    BUnit *u;
} BSide;

extern int Battle_GetInfoRank(Battle *, int, int, int);
extern int Battle_HasHouguCmd(int, unsigned char);

int Battle_IsHouguComing(void)
{
    Battle *b = Battle_Get();
    int r;
    BSide *s;
    if (!b || (b->flags & 0x40))
        return 0;
    s = ((BSide *)b->units);
    r = 0;
    if (s->u->kind == 0x27 && b->turn == 9)
        r = 1;
    else if (Battle_GetInfoRank(b, 1, 4, 1) >= 3 && Battle_HasHouguCmd(1, 1))
        r = 1;
    else if (Battle_HasHouguCmd(1, 0))
        r = 1;
    return r;
}
}
