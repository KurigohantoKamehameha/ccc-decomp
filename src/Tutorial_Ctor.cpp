#include "game/funcs.h"
#include "game/tutorial.h"

#ifdef __cplusplus
extern "C" {
#endif
void Tutorial_SetPage(void *, int);
void Task_SetPriority(void *, int);
extern void *g_Tutorial;
extern int g_RootTask;
extern int Tutorial_vtable;

void *Tutorial_Ctor(Tutorial *tutorial, int page)
{
    Task_Ctor(tutorial, 0);
    tutorial->vtable = &Tutorial_vtable;
    tutorial->tutorialId = -1;
    tutorial->page = 0;
    tutorial->pageCount = 0;
    tutorial->fadeMode = 0;
    tutorial->fadeColor = 0;
    g_Tutorial = tutorial;
    Task_AddChild(g_RootTask, (int)(tutorial));
    Task_SetPriority(tutorial, 0);
    Tutorial_SetPage(tutorial, page);
    return tutorial;
}

#ifdef __cplusplus
}
#endif
