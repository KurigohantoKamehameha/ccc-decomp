#include "game/funcs.h"
typedef struct Mob { int flags; char p[0x1C]; int anim; } Mob;
typedef struct O { char p0[0x48]; Mob *mob; char p4c[0x54]; int fA0; char pa4[4]; int fA8; int state; } O;
int func_08805944(void);
void Task_SetEnabled(O *, int);
void DayResult_SetState(O *, int);
void func_088A2A4C(void);
void DayResult_UpdateAnimation(O *o)
{
    int id;
    switch (o->state) {
    case 0:
        Mob_Play(o->mob, -1, 0, 0);
        o->state = 10;
        break;
    case 10:
        id = o->mob->anim / 256;
        if (id == 0x23 || id == 0x7D) Se_Play(0x21B);
        if (o->mob->flags & 2) o->state = 20;
        break;
    case 20:
        if (o->mob->flags & 2) {
            if (func_08805944() == -1) {
                o->fA0 |= 2;
                Task_SetEnabled(o, 0);
                o->state = 21;
            } else {
                DayResult_SetState(o, 2);
            }
        }
        break;
    case 21:
        break;
    }
    func_088A2A4C();
}
