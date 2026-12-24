#include "game/mem_funcs.h"
#include "game/select_funcs.h"
#include "game/select_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void Select_Open(void)
{
    int temp_v0;
    int var_s1;

    var_s1 = 0;
    temp_v0 = (int)(Mem_New(0xC0));
    if (temp_v0 != 0) {
        Select_Ctor(temp_v0);
        var_s1 = temp_v0;
    }
    D_08A29524 = (void *)var_s1;
    Select_CreateMob(var_s1);
}

#ifdef __cplusplus
}
#endif
