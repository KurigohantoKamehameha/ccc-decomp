#include "game/screen_state.h"
#include "game/layout.h"
#include "game/progress.h"
#include "game/layout_funcs.h"
#include "game/progress_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/progress_globals.h"

extern const ScreenStateFunc Progress_LoadPack_method;
unsigned int *ProgressState_Ctor(unsigned int *param_1);

int Progress_Ctor(Progress *progress, unsigned int kind)
{
    Task_Ctor(progress, 0);
    progress->vtable = &Progress_vtable;
    Layout_Init((Layout *)((char *)&progress->layout));
    ProgressState_Ctor((char *)&progress->state);
    progress->kind = kind;
    Task_AddChild(g_RootTask, progress);
    Task_SetPriority(progress, 7);
    Progress_SetState((char *)&progress->state, Progress_LoadPack_method, 0);
    return progress;
}
