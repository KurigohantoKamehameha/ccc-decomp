#include "game/se_voice_funcs.h"
#include "game/se_globals.h"

extern "C" {

void SeVoice_Clear(void)
{
    int var_a1;
    void *var_a0;
    if (!var_a1) {
    }
    var_a0 = g_SeVoices;
    var_a1 = 0;
    *((int *)(((signed char *)var_a0) + 4)) = 0;
    do {
        *((signed char *)(((signed char *)var_a0) + 0x28)) = 0;
        *((int *)(((signed char *)var_a0) + 8)) = 0;
        *((int *)(((signed char *)var_a0) + 0xC)) = 0;
        *((int *)(((signed char *)var_a0) + 0x10)) = 0;
        *((int *)(((signed char *)var_a0) + 0x14)) = 0;
        *((int *)(((signed char *)var_a0) + 0x18)) = 0;
        *((signed char *)(((signed char *)var_a0) + 0x30)) = 0;
        *((signed char *)(((signed char *)var_a0) + 0x31)) = 0;
        *((signed char *)(((signed char *)var_a0) + 0x32)) = 0;
        var_a1 = var_a1 + 1;
        var_a0 = (void *)(((signed char *)var_a0) + 0x2C);
    } while (var_a1 < 0x20);
}
}
