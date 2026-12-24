#include "game/funcs.h"
#include "game/mob.h"
#include "game/day_result.h"

extern "C" {
int Day_GetRound(void);
void Task_SetEnabled(DayResult *, int);
void DayResult_SetState(DayResult *, int);
void SgPack_Update(void);

void DayResult_UpdateAnimation(DayResult *dayResult)
{
    int id;
    switch (dayResult->state) {
    case 0:
        Mob_Play((int)((Mob *)dayResult->mob), -1, 0, 0);
        dayResult->state = 10;
        break;
    case 10:
        id = ((Mob *)dayResult->mob)->time / 256;
        if (id == 0x23 || id == 0x7D)
            Se_Play(0x21B);
        if (((Mob *)dayResult->mob)->flags & 2)
            dayResult->state = 20;
        break;
    case 20:
        if (((Mob *)dayResult->mob)->flags & 2) {
            if (Day_GetRound() == -1) {
                dayResult->animFlags |= 2;
                Task_SetEnabled(dayResult, 0);
                dayResult->state = 21;
            } else {
                DayResult_SetState(dayResult, 2);
            }
        }
        break;
    case 21:
        break;
    }
    SgPack_Update();
}
}
