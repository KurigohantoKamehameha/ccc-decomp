#include "game/svt_select_funcs.h"

extern "C" {
extern int g_SvtSelectText;

void SvtSelect_StaticInit(void)
{
    *((int *)(((signed char *)(&g_SvtSelectText)) + 4)) = (*((int *)(((signed char *)(&g_SvtSelectText)) + 0)) = 0);
}
}
