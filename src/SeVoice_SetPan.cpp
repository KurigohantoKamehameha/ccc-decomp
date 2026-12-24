#include "game/se_voice_funcs.h"
#include "game/se_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
int func_0899B8AC(int, int);
int func_0899B9CC(int, int);

void SeVoice_SetPan(int arg0, int arg1, int arg2, int arg3)
{
    int temp_s1;
    int temp_v0;

    temp_v0 = SeVoice_Find(arg0);
    if (temp_v0 != -1) {
        temp_s1 = temp_v0 * 0x2C;
        func_0899B8AC((*(int *)((char *)(((*(int *)&g_SeVoices) + temp_s1)) + 0x18)), arg1);
        func_0899B9CC((*(int *)((char *)(((*(int *)&g_SeVoices) + temp_s1)) + 0x18)), arg1);
    }
}

#ifdef __cplusplus
}
#endif
