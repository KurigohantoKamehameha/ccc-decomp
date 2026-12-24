#include "game/day_end_funcs.h"
#include "game/day_end_globals.h"

extern "C" {
int __record_needed_destruction(int *, int *);
extern int D_08A293F4;

void DayEnd_InitGlobal(void)
{
    int *new_var;
    new_var = (int *)&g_DayEndPos;
    *((int *)(((signed char *)(&g_DayEndPos)) - -0)) = 0;
    *((int *)(((signed char *)new_var) + 4)) = 0;
    __record_needed_destruction(&D_08A293F4, (int *)&g_DayEndPos);
}
}
