#include "game/battle_unit.h"

extern "C" {

struct Anim {
    char p[0x84];
    int length;
};

struct Camera {
    char p[0x558];
    float time;
    Anim *anim;

    bool Late() { return (float)anim->length <= time; }

    int Done()
    {
        if (anim)
            return Late();
        return 1;
    }
};

extern Camera *g_Camera;
int CharaId_HasAdvanceCam(int);
int CharaId_HasReturnCam(int);
int Model_IsMotionDone(void *);
int BattleUnit_IsMoveDone(BattleUnit *);
void BattleUnit_SetState(BattleUnit *, int, int);
int Battle_TestFlags(int);
void BattleUnit_PlayMotion(BattleUnit *, int, int);

inline int Busy1(char *a)
{
    return Model_IsMotionDone(a + 0x3F0);
}

inline int Busy(BattleUnit *u)
{
    return Busy1(((char *)u->actor));
}

int BattleUnit_IsStateDone(BattleUnit *unit)
{
    int r = 1;
    switch (unit->state) {
    case 1:
        if (CharaId_HasAdvanceCam(unit->kind)) {
            int a = Busy(unit);
            int d = g_Camera->Done();
            r = (a != 0) & (d != 0);
        } else if (BattleUnit_IsMoveDone(unit))
            r = 0;
        break;
    case 2:
        if (CharaId_HasReturnCam(unit->kind)) {
            int a = Busy(unit);
            int d = g_Camera->Done();
            r = (a != 0) & (d != 0);
        } else if (BattleUnit_IsMoveDone(unit))
            r = 0;
        if (r) {
            BattleUnit_SetState(unit, 3, 0);
            r = 0;
        }
        break;
    default:
        if (unit->motionId == 0x76C) {
            if (Busy(unit)) {
                if (Battle_TestFlags(4)) {
                    BattleUnit_PlayMotion(unit, 0x4CE, 0);
                    r = 0;
                } else if (Battle_TestFlags(0x80)) {
                    BattleUnit_PlayMotion(unit, 0x4CF, 0);
                    r = 0;
                }
            } else
                r = 0;
        } else
            r = Busy(unit);
        break;
    }
    return r;
}
}
