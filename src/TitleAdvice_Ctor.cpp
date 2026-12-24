#include "game/funcs.h"
#include "game/title_advice.h"
#include "game/title_advice_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern void *g_TitleAdvice;
extern int g_RootTask;
extern int TitleAdvice_vtable;

void *TitleAdvice_Ctor(TitleAdvice *advice)
{
    Task_Ctor(advice, 0);
    advice->vtable = &TitleAdvice_vtable;
    advice->mob = 0;
    advice->stepFrames = 0;
    Task_AddChild(g_RootTask, (int)(advice));
    TitleAdvice_Start(advice);
    g_TitleAdvice = advice;
    return advice;
}

#ifdef __cplusplus
}
#endif
