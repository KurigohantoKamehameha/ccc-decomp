#include "game/master_param_funcs.h"
#include "game/master_param_globals.h"

extern "C" {
int memcpy(void *, int, int);

int MasterParam_Copy(void *arg0, int arg1)
{
    void *new_var;
    int new_var2;
    short temp_a0;
    memcpy(arg0, (new_var2 = (int)g_MasterParamTbl) + (arg1 * 0x12), 0x12);
    temp_a0 = *((short *)(((signed char *)arg0) + 4));
    new_var = arg0;
    *((short *)(((signed char *)new_var) + 0x14)) = temp_a0;
    *((short *)(((signed char *)arg0) + 0x12)) = temp_a0;
    return 1;
}
}
