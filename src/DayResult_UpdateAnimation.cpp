#include "game/funcs.h"
#include "game/mob.h"
#include "game/day_result.h"

extern "C" {
int Day_GetRound(void);
void Task_SetEnabled(DayResult *, int);
void DayResult_SetState(DayResult *, int);
void SgPack_Update(void);

void DayResult_UpdateAnimation(DayResult *o)
{
    int id;
    switch (o->state) {
    case 0:
        Mob_Play((int)((Mob *)o->mob), -1, 0, 0);
        o->state = 10;
        break;
    case 10:
        id = ((Mob *)o->mob)->time / 256;
        if (id == 0x23 || id == 0x7D)
            Se_Play(0x21B);
        if (((Mob *)o->mob)->flags & 2)
            o->state = 20;
        break;
    case 20:
        if (((Mob *)o->mob)->flags & 2) {
            if (Day_GetRound() == -1) {
                o->animFlags |= 2;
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
    SgPack_Update();
}
}
