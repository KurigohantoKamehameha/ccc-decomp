#include "game/unsized.h"
extern int _sceSsVoice_getVoiceByChannel2(unsigned, int);
extern int D_08A2C490;
extern int D_08AF4A7C[UNSIZED];
extern int sceKernelLockLwMutex(void *, int, void *);
extern int sceKernelUnlockLwMutex(void *, int);

int sceSsGetVoice(unsigned channel, int group)
{
    int result = 0;
    if (D_08A2C490 == -1)
        return result;
    if (channel >= 16)
        return result;
    sceKernelLockLwMutex(D_08AF4A7C, 1, 0);
    result = _sceSsVoice_getVoiceByChannel2(channel, group);
    sceKernelUnlockLwMutex(D_08AF4A7C, 1);
    return result;
}
