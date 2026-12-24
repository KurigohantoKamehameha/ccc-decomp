#include "game/bpt.h"

extern "C" int Task_SetEnabled(Bpt*, int);
extern "C" int Bpt_Reset(Bpt *bpt)
{
    bpt->f5C = 0;
    int result = Task_SetEnabled(bpt, 0);
    return result;
}
