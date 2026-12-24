#include "game/tutorial.h"
#include "game/tutorial_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tutorial_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int Tutorial_vtable;

void *Tutorial_Ctor(Tutorial *tutorial, int page)
{
    Task_Ctor((Task *)tutorial, 0);
    tutorial->vtable = &Tutorial_vtable;
    tutorial->tutorialId = -1;
    tutorial->page = 0;
    tutorial->pageCount = 0;
    tutorial->fadeMode = 0;
    tutorial->fadeColor = 0;
    g_Tutorial = tutorial;
    Task_AddChild((Task *)g_RootTask, (Task *)tutorial);
    Task_SetPriority((Task *)tutorial, 0);
    Tutorial_SetPage(tutorial, page);
    return tutorial;
}

#ifdef __cplusplus
}
#endif
