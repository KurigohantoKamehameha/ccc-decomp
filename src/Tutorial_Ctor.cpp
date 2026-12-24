#include "game/funcs.h"
#include "game/tutorial.h"

#ifdef __cplusplus
extern "C" {
#endif
void Tutorial_SetPage(void *, int);
void Task_SetPriority(void *, int);
extern void *g_Tutorial;
extern int g_TaskList;
extern int Tutorial_vtable;

void *Tutorial_Ctor(Tutorial *tutorial, int page)
{
    List_Init(tutorial, 0);
    tutorial->vtable = &Tutorial_vtable;
    tutorial->f48 = -1;
    tutorial->f50 = 0;
    tutorial->f54 = 0;
    tutorial->f58 = 0;
    tutorial->f68 = 0;
    g_Tutorial = tutorial;
    List_PushBack(g_TaskList, (int)(tutorial));
    Task_SetPriority(tutorial, 0);
    Tutorial_SetPage(tutorial, page);
    return tutorial;
}

#ifdef __cplusplus
}
#endif
