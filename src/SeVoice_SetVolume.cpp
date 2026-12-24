#include "game/se_voice_funcs.h"
#include "game/se_globals.h"

extern "C" {
typedef int code(...);

int func_0899B81C(...);
int func_0899B93C(...);

void SeVoice_SetVolume(int param_1, unsigned int param_2)
{
    int iVar1;

    iVar1 = SeVoice_Find(param_1);
    if (iVar1 != -1) {
        iVar1 = iVar1 * 0x2c;
        func_0899B81C(*(unsigned int *)((*(int *)&g_SeVoices) + iVar1 + 0x18), param_2);
        func_0899B93C(*(unsigned int *)((*(int *)&g_SeVoices) + iVar1 + 0x18), param_2);
        *(char *)((*(int *)&g_SeVoices) + iVar1 + 0x30) = (char)param_2;
    }
    return;
}
}
