#include "game/battle_unit.h"
#include "game/battle_motion_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/motion_set_funcs.h"

extern "C" {
struct A {
    char p[0x14];
    int slot;
    char q[0x8DC - 0x18];
    unsigned int *model;
};

void BattleUnit_PlayMotion(BattleUnit *unit, int id, int mode)
{
    int flip = BattleMotion_IsLoop(id);
    int prev = unit->motionId;
    int show;
    struct A *a;
    if (mode > 0)
        flip = mode != 1;
    show = (prev == 0x3EA) | (id == 0x3EA);
    if (prev == 0x3EA && (id == 0x3F3 || id == 0x3F2))
        show = 0;
    if (prev == 0x640 || id == 0x640 || prev == 0x641 || id == 0x641)
        show = 0;
    if (prev == 0x514 || id == 0x514)
        show = 0;
    if (prev == 0x51E || id == 0x51E)
        show = 0;
    if (prev == 0x528 || id == 0x528)
        show = 0;
    if (prev == 0x532 || id == 0x532)
        show = 0;
    if (prev == 0x578 || id == 0x578)
        show = 0;
    if (prev == 0x582 || id == 0x582)
        show = 0;
    if (prev == 0x58C || id == 0x58C)
        show = 0;
    if (prev == 0x596 || id == 0x596)
        show = 0;
    if (prev == 0x5A0 || id == 0x5A0)
        show = 0;
    if (prev == 0x5AA || id == 0x5AA)
        show = 0;
    if (prev == 0x3F2)
        show = 0;
    a = (A *)unit->actor;
    if (a) {
        unit->motionId = id;
        if (flip)
            *a->model |= 1;
        else
            *a->model &= ~1;
        if (show)
            *a->model |= 4;
        else
            *a->model &= ~4;
        MotionSet_Play((int)a->model, -1, id, a->slot, 0, 0.0f);
    }
}
}
