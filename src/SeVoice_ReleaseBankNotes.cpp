#include "game/psp_funcs.h"
#include "game/se_voice_funcs.h"
#include "game/se_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
int func_0899B6F8(int);

void SeVoice_ReleaseBankNotes(int arg0)
{
    int var_a0;
    int var_s2;
    int var_s3;
    void *temp_a0;

    var_s3 = 0;
    var_s2 = 0;
    do {
        temp_a0 = (void *)((*(int *)&g_SeVoices) + var_s2);
        if (((*(unsigned char *)((char *)temp_a0 + 0x28)) != 0) && ((*(int *)((char *)temp_a0 + 8)) == arg0)) {
            var_a0 = sceSsNoteOff(0, (*(int *)((char *)temp_a0 + 0x10)), (*(int *)((char *)temp_a0 + 0x14)));
            if (var_a0 == 0) {
                var_a0 = func_0899B6F8((*(int *)((char *)(((*(int *)&g_SeVoices) + var_s2)) + 0x18)));
            }
            if (var_a0 != 0) {
                (*(signed char *)((char *)(((*(int *)&g_SeVoices) + var_s2)) + 0x28)) = 0;
            }
        }
        var_s3 += 1;
        var_s2 += 0x2C;
    } while (var_s3 < 0x20);
}

#ifdef __cplusplus
}
#endif
