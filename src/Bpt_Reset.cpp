#include "game/bpt.h"

extern "C" int Task_SetEnabled(Bpt *, int);

extern "C" void Bpt_Reset(Bpt *bpt)
{
    bpt->text = 0;
    Task_SetEnabled(bpt, 0);
}
