#include "game/funcs.h"
#include "game/bpt.h"
#include "game/bpt_funcs.h"
extern "C" int g_RootTask;
extern "C" int Task_SetPriority(Bpt *, int);
extern "C" int Task_SetEnabled(Bpt *, int);

void Bpt_Init(Bpt *bpt)
{
    bpt->state = 0;
    bpt->text = 0;
    bpt->icon = 2;
    Task_AddChild(g_RootTask, (int)(bpt));
    Task_SetPriority(bpt, 7);
    Task_SetEnabled(bpt, 0);
}
