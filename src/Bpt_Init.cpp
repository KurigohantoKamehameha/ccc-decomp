#include "game/funcs.h"
#include "game/bpt.h"
extern "C" int g_TaskList;
extern "C" int Task_SetPriority(Bpt*, int);
extern "C" int Task_SetEnabled(Bpt*, int);
extern "C" int Bpt_Init(Bpt *bpt)
{
    bpt->state = 0;
    bpt->text = 0;
    bpt->icon = 2;
    List_PushBack(g_TaskList, (int)(bpt));
    Task_SetPriority(bpt, 7);
    int result = Task_SetEnabled(bpt, 0);
    return result;
}
