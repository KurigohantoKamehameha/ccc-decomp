#include "game/save.h"
#include "game/dead_end_funcs.h"
#include "game/mem_funcs.h"
#include "game/dead_end_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

int DeadEnd_Open(int arg0, int kind)
{
    int temp_a1;
    int temp_v0;
    int var_s3;

    if (g_DeadEnd == 0) {
        temp_a1 = g_GameState.flags | 0x100000;
        g_GameState.flags = temp_a1;
        var_s3 = 0;
        temp_v0 = (int)Mem_New(0xD0);
        if (temp_v0 != 0) {
            DeadEnd_Ctor((DeadEnd *)temp_v0, arg0, kind);
            var_s3 = temp_v0;
        }
        g_DeadEnd = (DeadEnd *)var_s3;
    }
    return g_DeadEnd != 0;
}

#ifdef __cplusplus
}
#endif
