#include "game/sg_dir_funcs.h"
#include "game/sg_dir_globals.h"

extern "C" {
int __record_needed_destruction(int *, int *);
extern int g_SgDirGlobalDtorNode;

void SgDir_StaticInit(void)
{
    int *new_var;
    new_var = (int *)&g_SgDirText;
    *((int *)(((signed char *)(&g_SgDirText)) + 0)) = 0;
    *((int *)(((signed char *)new_var) + 4)) = 0;
    new_var = &g_SgDirGlobalDtorNode;
    __record_needed_destruction(new_var, (int *)&g_SgDirText);
}
}
