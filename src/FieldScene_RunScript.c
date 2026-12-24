#include "game/funcs.h"
#include "game/script.h"
typedef unsigned int undefined4;
typedef unsigned int uint;

undefined4 FieldScene_RunScript(int param_1, int param_2)
{
    int new_var;
    int new_var2;
    int new_var3;
    if (((*((int *)(param_1 + 0x5c))) != 0) && ((*((int *)(param_1 + 0x154))) != 0)) {
        new_var = param_1 + 0x80;
        new_var3 = (new_var2 = (*((int *)(param_1 + 0x5c))) + ((2 * param_2) * 2));
        Script_RunAt(new_var, (*((int *)(param_1 + 0xc4))) + (*((int *)new_var3)));
    }
    return 1;
}
