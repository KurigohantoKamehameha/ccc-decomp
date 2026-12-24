#include "game/save.h"
#include "game/mem_funcs.h"
#include "game/name_entry_funcs.h"
#include "game/name_entry_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

int NameEntry_Open(void)
{
    int temp_a1;
    int temp_v0;
    int var_s1;

    if (g_NameEntry == 0) {
        temp_a1 = g_GameState.flags | 0x100000;
        g_GameState.flags = temp_a1;
        var_s1 = 0;
        temp_v0 = (int)Mem_New(0x350);
        if (temp_v0 != 0) {
            NameEntry_Init((NameEntryView *)temp_v0);
            var_s1 = temp_v0;
        }
        g_NameEntry = (NameEntry *)var_s1;
    }
    return g_NameEntry != 0;
}

#ifdef __cplusplus
}
#endif
