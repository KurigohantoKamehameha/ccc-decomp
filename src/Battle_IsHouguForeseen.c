#include "game/funcs.h"
#include "game/protos.h"
#include "game/battle.h"
typedef struct BUnit { char p[0x18]; int kind; } BUnit;
typedef struct BSide { int f0; BUnit *u; } BSide;

extern int Battle_GetInfoRank(Battle *, int, int, int);
extern int Battle_HasHouguCmd(int, unsigned char);
int Battle_IsHouguForeseen(void)
{
    Battle *b = Battle_Get();
    int r;
    if (!b || (b->flags & 0x40)) return 0;
    r = 0;
    if (Battle_GetInfoRank(b, 1, 4, 1) >= 3 && Battle_HasHouguCmd(1, 1)) r = 1;
    return r;
}
