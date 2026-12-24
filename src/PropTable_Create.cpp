#include "game/funcs.h"
extern "C" {

typedef int s32;
typedef s32 M2C_UNK;
M2C_UNK memset(s32, M2C_UNK, s32);
extern s32 g_PropModels;
extern s32 g_PropCount;

s32 PropTable_Create(s32 arg0)
{
    s32 temp_s1;
    s32 new_var2;
    unsigned char new_var;
    s32 temp_v0;
    new_var = 4;
    if (arg0 != 0) {
        temp_s1 = arg0 * new_var;
        temp_v0 = (s32)(Mem_NewArray(temp_s1));
        g_PropModels = temp_v0;
        new_var2 = temp_v0;
        if (new_var2 != 0) {
            memset(new_var2, 0, temp_s1);
            g_PropCount = arg0;
            return 1;
        }
        return 0;
    }
    return 1;
}
}
