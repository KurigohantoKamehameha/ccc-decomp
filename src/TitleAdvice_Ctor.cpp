#include "game/title_advice.h"
#include "game/title_advice_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/title_advice_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int TitleAdvice_vtable;

void *TitleAdvice_Ctor(TitleAdvice *advice)
{
    Task_Ctor((Task *)advice, 0);
    advice->vtable = &TitleAdvice_vtable;
    advice->mob = 0;
    advice->stepFrames = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)advice);
    TitleAdvice_Start(advice);
    g_TitleAdvice = advice;
    return advice;
}

#ifdef __cplusplus
}
#endif
