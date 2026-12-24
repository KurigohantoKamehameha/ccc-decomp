#include "game/progress_funcs.h"
#include "game/progress_globals.h"

extern "C" {
int __record_needed_destruction(int *, int *);
extern int g_OptionMenuGlobalDtorNode;

void Progress_StaticInit(void)
{
    *((int *)(((signed char *)(&g_ProgressText)) + 4)) = (*((int *)(((signed char *)(&g_ProgressText)) + 0)) = 0);
    __record_needed_destruction(&g_OptionMenuGlobalDtorNode, (int *)&g_ProgressText);
}
}
