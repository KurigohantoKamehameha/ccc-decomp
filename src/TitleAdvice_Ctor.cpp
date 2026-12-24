#include "game/funcs.h"
#include "game/title_advice.h"

#ifdef __cplusplus
extern "C" {
#endif
void TitleAdvice_Start(void *);
extern void *g_TitleAdvice;
extern int g_TaskList;
extern int TitleAdvice_vtable;

void *TitleAdvice_Ctor(TitleAdvice *advice)
{
    List_Init(advice, 0);
    advice->vtable = &TitleAdvice_vtable;
    advice->mob = 0;
    advice->stepFrames = 0;
    List_PushBack(g_TaskList, (int)(advice));
    TitleAdvice_Start(advice);
    g_TitleAdvice = advice;
    return advice;
}

#ifdef __cplusplus
}
#endif
