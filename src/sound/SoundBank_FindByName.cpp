#include "game/libc_funcs.h"
#include "game/sound_bank_funcs.h"
#include "game/sound_bank_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

int SoundBank_FindByName(int name)
{
    int *filePtr;
    int index;

    index = 0;
    filePtr = (int *)&g_SoundBankFiles;
loop_1:
    if (strcmp((const char *)*filePtr, (const char *)name) != 0) {
        index += 1;
        filePtr += 1;
        if (index >= 0xF1) {
            return -1;
        }
        goto loop_1;
    }
    return index;
}

#ifdef __cplusplus
}
#endif
