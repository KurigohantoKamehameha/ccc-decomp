#include "game/chara_param_funcs.h"

extern "C" {
int CharaParam_FindIndex(int arg0)
{
    int var_s1;
    int var_s2;
    var_s2 = -(1 & 0xFFFFFFFFFFFFFFFF);
    var_s1 = 0;
loop_1:
    if (!(CharaParam_GetId(var_s1) != arg0)) {
        var_s2 = var_s1;
    } else {
        var_s1 += 1;
        if (var_s1 < 0x100) {
            goto loop_1;
        }
    }

    return var_s2;
}
}
