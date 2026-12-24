#include "game/info_mat_pop_funcs.h"

extern "C" {
int __record_needed_destruction(int *, int *);
extern int g_InfoMatPopGlobalDtorNode;
extern int g_InfoMatPopText;

void InfoMatPop_StaticInit(void)
{
    int *new_var;
    new_var = &g_InfoMatPopText;
    *((int *)(((signed char *)(&g_InfoMatPopText)) + 0)) = 0;
    *((int *)(((signed char *)new_var) + 4)) = 0;
    __record_needed_destruction(&g_InfoMatPopGlobalDtorNode, &g_InfoMatPopText);
}
}
