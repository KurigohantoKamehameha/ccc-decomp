#include "game/day_end_funcs.h"

extern "C" {
int __record_needed_destruction(int *, int *);
extern int D_08A293F4;
extern int g_DayEndPos;

void DayEnd_InitGlobal(void)
{
    int *new_var;
    new_var = &g_DayEndPos;
    *((int *)(((signed char *)(&g_DayEndPos)) - -0)) = 0;
    *((int *)(((signed char *)new_var) + 4)) = 0;
    __record_needed_destruction(&D_08A293F4, &g_DayEndPos);
}
}
