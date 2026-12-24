#include "game/screen_state.h"
#include "game/layout.h"
#include "game/advice.h"
#include "game/advice_funcs.h"
#include "game/layout_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/advice_globals.h"

extern const ScreenStateFunc Advice_LoadPack_method;
unsigned int *AdviceState_Ctor(unsigned int *param_1);

int Advice_Ctor(Advice *advice)
{
    Task_Ctor(advice, 0);
    advice->vtable = &Advice_vtable;
    Layout_Init((Layout *)((char *)&advice->layout));
    AdviceState_Ctor((char *)&advice->state);
    Task_AddChild(g_RootTask, advice);
    Task_SetPriority(advice, 7);
    Advice_SetState((char *)&advice->state, Advice_LoadPack_method, 0);
    return advice;
}
