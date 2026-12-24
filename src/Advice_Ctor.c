#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/advice.h"

extern int Advice_LoadPack_method;
extern int g_RootTask;
extern int Advice_vtable;
void Task_SetPriority(int param_1, int param_2);
unsigned int *AdviceState_Ctor(unsigned int *param_1);
void Advice_SetState(unsigned int param_1, unsigned int *param_2, unsigned char param_3);

int Advice_Ctor(Advice *advice)
{
    Task_Ctor(advice, 0);
    advice->vtable = &Advice_vtable;
    Layout_Init((Layout *)((char *)&advice->layout));
    AdviceState_Ctor((char *)&advice->state);
    Task_AddChild(g_RootTask, advice);
    Task_SetPriority(advice, 7);
    Advice_SetState((char *)&advice->state, &Advice_LoadPack_method, 0);
    return advice;
}
