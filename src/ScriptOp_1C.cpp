#include "game/funcs.h"
#include "game/protos.h"
#include "game/script.h"

extern "C" {
typedef struct Inv {
    int f0;
    int count;
} Inv;

int Inventory_GetFreeSpace(int a, int b);
int Inventory_Add(int a, int b, int c);

int *ScriptOp_1C(Script *s)
{
    int *a;
    int *b;
    int *c;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 1: {
        int v = Item_CountOwnedInCategory(2);
        s->res = v;
        s->res2 = v;
        s->pc++;
        break;
    }
    case 0x32: {
        int v;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        v = Inventory_GetFreeSpace(*a, *b);
        s->res = v;
        s->res2 = v;
        break;
    }
    case 0x33: {
        int v;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        v = Inventory_Add(*a, *b, *c);
        s->res = v;
        s->res2 = v;
        break;
    }
    case 0x34: {
        Inv *inv;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->res = 0;
        s->res2 = 0;
        inv = (Inv *)Item_GetInv(*a, *b);
        if (inv != 0) {
            s->res = inv->count;
            s->res2 = inv->count;
        }
        break;
    }
    }
    return s->pc;
}
}
