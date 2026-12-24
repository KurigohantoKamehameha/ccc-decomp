#include "game/funcs.h"
#include "game/save.h"

#ifdef __cplusplus
extern "C" {
#endif
int Shop_LoadAssets(int);
int Field_RunScript(int, int, int);
extern int g_Shop;

int Shop_Open(void)
{
    int temp_a1;
    int temp_v0;
    int var_s1;

    if (g_Shop == 0) {
        temp_a1 = g_GameState.flags | 0x100000;
        g_GameState.flags = temp_a1;
        Field_RunScript(2, temp_a1, 0x100000);
        var_s1 = 0;
        temp_v0 = (int)(Mem_New(0xDE0));
        if (temp_v0 != 0) {
            Shop_LoadAssets(temp_v0);
            var_s1 = temp_v0;
        }
        g_Shop = var_s1;
    }
    return g_Shop != 0;
}

#ifdef __cplusplus
}
#endif
