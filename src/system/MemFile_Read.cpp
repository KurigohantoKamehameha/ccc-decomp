#include "game/libc_funcs.h"
#include "game/mem_file_funcs.h"

extern "C" {
unsigned int MemFile_Read(int param_1, unsigned int param_2, unsigned char *param_3, int param_4, unsigned int param_5)
{
    unsigned int new_var;
    void *new_var2;
    if (param_1 == 0) {
        return 0;
    }
    new_var2 = (void *)(param_1 + param_4);
    if (param_2 < (param_4 + param_5)) {
        new_var = param_2;
        param_5 = param_5 - ((param_4 + param_5) - new_var);
    }
    memcpy(param_3, new_var2, param_5);
    return param_5;
}
}
