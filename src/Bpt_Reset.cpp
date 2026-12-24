#include "game/bpt.h"
#include "game/bpt_funcs.h"
#include "game/task_funcs.h"

void Bpt_Reset(Bpt *bpt)
{
    bpt->text = 0;
    Task_SetEnabled((Task *)bpt, 0);
}
