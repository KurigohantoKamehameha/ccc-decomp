#include "game/info_mat_pop_funcs.h"
#include "game/info_mat_pop_globals.h"

extern "C" {
int __record_needed_destruction(int *, int *);
extern int g_InfoMatPopGlobalDtorNode;

void InfoMatPop_StaticInit(void)
{
    int *new_var;
    new_var = (int *)&g_InfoMatPopText;
    *((int *)(((signed char *)(&g_InfoMatPopText)) + 0)) = 0;
    *((int *)(((signed char *)new_var) + 4)) = 0;
    __record_needed_destruction(&g_InfoMatPopGlobalDtorNode, (int *)&g_InfoMatPopText);
}
}
