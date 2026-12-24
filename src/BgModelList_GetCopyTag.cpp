#include "game/bg_model_list_funcs.h"

extern "C" {
int BgModelList_GetCopyTag(void)
{
    volatile char new_var;
    new_var = 0;
    return new_var;
}
}
