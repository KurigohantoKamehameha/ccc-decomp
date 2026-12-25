#include "game/libc_funcs.h"
#include "game/sound_bank_funcs.h"
#include "game/sound_bank_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

int SoundBank_FindByName(int arg0)
{
    int *var_s1;
    int var_s2;

    var_s2 = 0;
    var_s1 = (int *)&g_SoundBankFiles;
loop_1:
    if (strcmp((const char *)*var_s1, (const char *)arg0) != 0) {
        var_s2 += 1;
        var_s1 += 1;
        if (var_s2 >= 0xF1) {
            return -1;
        }
        goto loop_1;
    }
    return var_s2;
}

#ifdef __cplusplus
}
#endif
