#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/progress.h"

extern int Progress_LoadPack_method;
extern int g_RootTask;
extern int Progress_vtable;
void Task_SetPriority(int param_1, int param_2);
unsigned int *ProgressState_Ctor(unsigned int *param_1);
void Progress_SetState(unsigned int param_1, unsigned int *param_2, unsigned char param_3);

int Progress_Ctor(Progress *progress, unsigned int kind)
{
    Task_Ctor(progress, 0);
    progress->vtable = &Progress_vtable;
    Layout_Init((Layout *)((char *)&progress->layout));
    ProgressState_Ctor((char *)&progress->state);
    progress->kind = kind;
    Task_AddChild(g_RootTask, progress);
    Task_SetPriority(progress, 7);
    Progress_SetState((char *)&progress->state, &Progress_LoadPack_method, 0);
    return progress;
}
