#include "game/unsized.h"
extern int D_08A2C490;
extern int D_08AF4A7C[UNSIZED];
extern int sceKernelLockLwMutex(void *, int, void *);
extern int sceKernelUnlockLwMutex(void *, int);
extern unsigned sceSasGetPauseFlag(void);
extern int _sceSsVoice_noteOff(unsigned, int);

int func_0899B6F8(unsigned voice)
{
    int result = 0x80450001;
    if (D_08A2C490 == -1)
        return result;
    {
        sceKernelLockLwMutex(D_08AF4A7C, 1, 0);
        result = _sceSsVoice_noteOff(voice, (sceSasGetPauseFlag() >> voice) & 1);
        sceKernelUnlockLwMutex(D_08AF4A7C, 1);
    }
    return result;
}
