#include "game/save.h"
#include "game/field_funcs.h"
#include "game/mem_funcs.h"
#include "game/shop_funcs.h"
#include "game/shop_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

int Shop_Open(void)
{
    int temp_a1;
    int temp_v0;
    int var_s1;

    if (g_Shop == 0) {
        temp_a1 = g_GameState.flags | 0x100000;
        g_GameState.flags = temp_a1;
        Field_RunScript(2);
        var_s1 = 0;
        temp_v0 = (int)(Mem_New(0xDE0));
        if (temp_v0 != 0) {
            Shop_LoadAssets((void *)temp_v0);
            var_s1 = temp_v0;
        }
        g_Shop = (Shop *)var_s1;
    }
    return g_Shop != 0;
}

#ifdef __cplusplus
}
#endif
