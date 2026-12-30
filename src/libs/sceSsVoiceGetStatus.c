#include "game/unsized.h"
extern int D_08A2C490;
extern int D_08AF4A7C[UNSIZED];
extern int sceKernelLockLwMutex(void *, int, void *);
extern int sceKernelUnlockLwMutex(void *, int);
extern int _sceSsVoice_getVoiceStatus(unsigned);

int sceSsVoiceGetStatus(unsigned voice)
{
    int result = 0x80450001;
    if (D_08A2C490 != -1) {
        sceKernelLockLwMutex(D_08AF4A7C, 1, 0);
        result = _sceSsVoice_getVoiceStatus(voice);
        sceKernelUnlockLwMutex(D_08AF4A7C, 1);
    }
    return result;
}
