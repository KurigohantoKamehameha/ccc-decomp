#include "game/battle.h"
struct Side2 { int cmd[6]; char p[0xA4]; int fBC; char q[0x10]; int fD0; char r[0x38];
 int Cmd(int i) { int *c = cmd; return c[i]; } };
struct Bat { char p[0x104]; Side2 side[2]; };
extern "C" {
void func_0884DC30(Battle *, int);
void func_0884DC38(Battle *);
int func_0884EE44(Battle *, int, int, int);
struct Unit2 { char p[0x1140]; unsigned int flags; };
void func_0884F62C(Battle *b, int i, unsigned char c, unsigned char d)
{
    int o = 0;
    int turn, cmd;
    if (d) {
        func_0884DC30(b, 0);
        turn = ((Bat *)b)->side[i].fD0;
        cmd = ((Bat *)b)->side[i].cmd[b->actionIdx];
    } else {
        func_0884DC38(b);
        turn = ((Bat *)b)->side[i].fD0;
        cmd = ((Bat *)b)->side[i].cmd[b->actionIdx];
    }
    o = i == 0;
    ((Bat *)b)->side[i].fBC = func_0884EE44(b, i, cmd, turn % 3);
    BattleUnit *u = Battle_UnitAt(b->units, i);
    if (u)
        ((Unit2 *)u)->flags |= 0x10;
    if (c) {
        ((Bat *)b)->side[o].fBC = func_0884EE44(b, o, ((Bat *)b)->side[o].cmd[b->actionIdx], 0);
    } else {
        int r = func_0884EE44(b, o, ((Bat *)b)->side[o].cmd[b->actionIdx], 0);
        if (((Bat *)b)->side[i].fBC == 8) {
            if (r == 8) {
                b->f330[o] |= 2;
                b->f330[o] |= 4;
            } else {
                ((Bat *)b)->side[o].fBC = r;
                BattleUnit *v = Battle_UnitAt(b->units, o);
                ((Unit2 *)v)->flags |= 0x10;
                ((Unit2 *)v)->flags |= 0x80;
            }
        } else {
            b->f330[o] |= 2;
            b->f330[o] |= 4;
        }
    }
}
}
