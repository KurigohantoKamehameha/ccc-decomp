#include "game/save.h"

#ifdef __cplusplus
extern "C" {
#endif
int DeadEnd_Ctor(int, int, int);
int Mem_New(int, int, int);
extern int g_DeadEnd;

int DeadEnd_Open(int arg0, int arg1)
{
    int temp_a1;
    int temp_v0;
    int var_s3;

    if (g_DeadEnd == 0) {
        temp_a1 = g_GameState.flags | 0x100000;
        g_GameState.flags = temp_a1;
        var_s3 = 0;
        temp_v0 = Mem_New(0xD0, temp_a1, 0x100000);
        if (temp_v0 != 0) {
            DeadEnd_Ctor(temp_v0, arg0, arg1);
            var_s3 = temp_v0;
        }
        g_DeadEnd = var_s3;
    }
    return g_DeadEnd != 0;
}

#ifdef __cplusplus
}
#endif
