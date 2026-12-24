#include "game/battle.h"
struct Side2 { int cmd[6]; char p[0xA4]; int fBC; char q[0x10]; int fD0; char r[0x38];
 int Cmd(int i) { int *c = cmd; return c[i]; } };
struct Bat { char p[0x104]; Side2 side[2]; };
extern "C" {
void Battle_SetChain(Battle *, int);
void Battle_IncChain(Battle *);
int Battle_GetUnitActionForCmd(Battle *, int, int, int);
struct Unit2 { char p[0x1140]; unsigned int flags; };
void Battle_SelectUnitAction(Battle *b, int i, unsigned char c, unsigned char d)
{
    int o = 0;
    int turn, cmd;
    if (d) {
        Battle_SetChain(b, 0);
        turn = ((Bat *)b)->side[i].fD0;
        cmd = ((Bat *)b)->side[i].cmd[b->actionIdx];
    } else {
        Battle_IncChain(b);
        turn = ((Bat *)b)->side[i].fD0;
        cmd = ((Bat *)b)->side[i].cmd[b->actionIdx];
    }
    o = i == 0;
    ((Bat *)b)->side[i].fBC = Battle_GetUnitActionForCmd(b, i, cmd, turn % 3);
    BattleUnit *u = Battle_UnitAt(b->units, i);
    if (u)
        ((Unit2 *)u)->flags |= 0x10;
    if (c) {
        ((Bat *)b)->side[o].fBC = Battle_GetUnitActionForCmd(b, o, ((Bat *)b)->side[o].cmd[b->actionIdx], 0);
    } else {
        int r = Battle_GetUnitActionForCmd(b, o, ((Bat *)b)->side[o].cmd[b->actionIdx], 0);
        if (((Bat *)b)->side[i].fBC == 8) {
            if (r == 8) {
                b->unitFlags[o] |= 2;
                b->unitFlags[o] |= 4;
            } else {
                ((Bat *)b)->side[o].fBC = r;
                BattleUnit *v = Battle_UnitAt(b->units, o);
                ((Unit2 *)v)->flags |= 0x10;
                ((Unit2 *)v)->flags |= 0x80;
            }
        } else {
            b->unitFlags[o] |= 2;
            b->unitFlags[o] |= 4;
        }
    }
}
}
