#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/prop_table_funcs.h"

extern "C" {
extern int g_PropModels;
extern int g_PropCount;

int PropTable_Create(int arg0, int arg1, int arg2, int arg3)
{
    int temp_s1;
    int new_var2;
    unsigned char new_var;
    int temp_v0;
    new_var = 4;
    if (arg0 != 0) {
        temp_s1 = arg0 * new_var;
        temp_v0 = (int)(Mem_NewArray(temp_s1));
        g_PropModels = temp_v0;
        new_var2 = temp_v0;
        if (new_var2 != 0) {
            memset((void *)new_var2, 0, temp_s1);
            g_PropCount = arg0;
            return 1;
        }
        return 0;
    }
    return 1;
}
}
