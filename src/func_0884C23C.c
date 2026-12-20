#include "game/funcs.h"
#include "game/protos.h"
typedef struct BUnit { char p[0x18]; int kind; } BUnit;
typedef struct BSide { int f0; BUnit *u; } BSide;
typedef struct Battle { char p0[0x54]; unsigned int flags; char p58[0xE8 - 0x58]; int turn; char pEC[0xF4 - 0xEC]; BSide side[2]; } Battle;
extern int func_08834964(Battle *, int, int, int);
extern int func_0884BB68(int, unsigned char);
int func_0884C23C(void)
{
    Battle *b = Battle_Get();
    int r;
    BSide *s;
    if (!b || (b->flags & 0x40)) return 0;
    s = b->side;
    r = 0;
    if (s->u->kind == 0x27 && b->turn == 9) r = 1;
    else if (func_08834964(b, 1, 4, 1) >= 3 && func_0884BB68(1, 1)) r = 1;
    else if (func_0884BB68(1, 0)) r = 1;
    return r;
}
