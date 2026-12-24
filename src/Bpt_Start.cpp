#include "game/bpt.h"
#include "game/bpt_funcs.h"
#include "game/task_funcs.h"
#include "game/text_funcs.h"

extern "C" {
void Bpt_Start(Bpt *bpt, unsigned int src, unsigned int param_3, int arg3)
{
    unsigned int uVar1;

    bpt->text = (void *)src;
    bpt->state = 0;
    bpt->alpha = 0;
    bpt->fadeFrame = 0;
    bpt->icon = param_3;
    uVar1 = Text_Parse((char *)src, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0, 0, 0, 0, 0, 10);
    bpt->tileCount = uVar1;
    Task_SetEnabled((Task *)bpt, 1);
    return;
}
}
