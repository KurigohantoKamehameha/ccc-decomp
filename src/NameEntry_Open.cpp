#include "game/save.h"

#ifdef __cplusplus
extern "C" {
#endif
int NameEntry_Init(int);
int Mem_New(int, int, int);
extern int g_NameEntry;

int NameEntry_Open(void)
{
    int temp_a1;
    int temp_v0;
    int var_s1;

    if (g_NameEntry == 0) {
        temp_a1 = g_GameState.flags | 0x100000;
        g_GameState.flags = temp_a1;
        var_s1 = 0;
        temp_v0 = Mem_New(0x350, temp_a1, 0x100000);
        if (temp_v0 != 0) {
            NameEntry_Init(temp_v0);
            var_s1 = temp_v0;
        }
        g_NameEntry = var_s1;
    }
    return g_NameEntry != 0;
}

#ifdef __cplusplus
}
#endif
