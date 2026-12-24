#include "game/sg_funcs.h"
#include "game/sg_globals.h"
#include "game/text_globals.h"

extern "C" {
extern int g_SgTextSize;

void Sg_StaticInit(void)
{
    int *new_var;
    int *var_a0;
    int *var_a1;
    unsigned int var_a1_2;
    unsigned int var_a2;
    var_a0 = (int *)&g_SgFiles;
    *((int *)(((signed char *)(&g_SgFiles)) + 0)) = 0;
    *((int *)(((signed char *)(&g_SgFiles)) + 4)) = 0;
    *((int *)(((signed char *)(&g_SgFiles)) + 8)) = 0;
    *((int *)(((signed char *)(&g_SgFiles)) + 0xC)) = 0;
    *((int *)(((signed char *)(&g_SgFiles)) + 0x10)) = 0;
    *((int *)(((signed char *)(&g_SgFiles)) + 0x14)) = 0;
    var_a2 = 0;
    var_a1 = (int *)&g_SgFiles;
    do {
        *((int *)(((signed char *)var_a1) + 0x18)) = 0;
        var_a2 += 1;
        var_a1 = (int *)(((signed char *)var_a1) + 4);
    } while (var_a2 < 5U);
    var_a1_2 = 0;
    do {
        *((int *)(((signed char *)var_a0) + 0x2C)) = 0;
        var_a1_2 += 1;
        var_a0 = (int *)(((signed char *)var_a0) + 4);
    } while (var_a1_2 < 5U);
    new_var = &g_SgTextSize;
    *((float *)(((signed char *)(&g_SgTextSize)) + 0)) = (float)g_DefaultTextSize;
    *((float *)(((signed char *)new_var) + 4)) = (float)g_DefaultTextSize;
}
}
