#include "game/battle.h"

struct U {
    char p[0x18];
    int kind;
    char q[0x114];
    float speed;
    int time;
};

int Battle_SetReturnSpeed(struct Battle *battle)
{
    struct U **u = battle->units;
    struct U *a = u[0];
    a->speed = 2.0f;
    a->time = 10;
    a = u[1];
    a->speed = 2.0f;
    a->time = 10;
    char zero = 0;
    if (u[0]->kind == 0x11 || u[0]->kind == 0x12 || u[0]->kind == 0x13 || u[0]->kind == 0x14 || u[0]->kind == 0x26)
        return 1;
    return zero;
}
