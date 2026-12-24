#include "game/battle.h"

struct Side2 {
    int cmd[6];
    char p[0xA4];
    int action;
    char q[0x10];
    int chainCount;
    char r[0x38];

    int Cmd(int i)
    {
        int *c = cmd;
        return c[i];
    }
};

struct Bat {
    char p[0x104];
    Side2 side[2];
};

extern "C" {
void Battle_SetChain(Battle *, int);
void Battle_IncChain(Battle *);
int Battle_GetUnitActionForCmd(Battle *, int, int, int);

struct Unit2 {
    char p[0x1140];
    unsigned int flags;
};

void Battle_SelectUnitAction(Battle *battle, int i, unsigned char c, unsigned char d)
{
    int o = 0;
    int turn, cmd;
    if (d) {
        Battle_SetChain(battle, 0);
        turn = ((Bat *)battle)->side[i].chainCount;
        cmd = ((Bat *)battle)->side[i].cmd[battle->actionIdx];
    } else {
        Battle_IncChain(battle);
        turn = ((Bat *)battle)->side[i].chainCount;
        cmd = ((Bat *)battle)->side[i].cmd[battle->actionIdx];
    }
    o = i == 0;
    ((Bat *)battle)->side[i].action = Battle_GetUnitActionForCmd(battle, i, cmd, turn % 3);
    BattleUnit *u = Battle_UnitAt(battle->units, i);
    if (u)
        ((Unit2 *)u)->flags |= 0x10;
    if (c) {
        ((Bat *)battle)->side[o].action =
            Battle_GetUnitActionForCmd(battle, o, ((Bat *)battle)->side[o].cmd[battle->actionIdx], 0);
    } else {
        int r = Battle_GetUnitActionForCmd(battle, o, ((Bat *)battle)->side[o].cmd[battle->actionIdx], 0);
        if (((Bat *)battle)->side[i].action == 8) {
            if (r == 8) {
                battle->unitFlags[o] |= 2;
                battle->unitFlags[o] |= 4;
            } else {
                ((Bat *)battle)->side[o].action = r;
                BattleUnit *v = Battle_UnitAt(battle->units, o);
                ((Unit2 *)v)->flags |= 0x10;
                ((Unit2 *)v)->flags |= 0x80;
            }
        } else {
            battle->unitFlags[o] |= 2;
            battle->unitFlags[o] |= 4;
        }
    }
}
}
