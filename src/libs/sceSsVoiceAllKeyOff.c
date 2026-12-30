#include "game/unsized.h"
extern int D_08A2C490;
extern int D_08AF4A7C[UNSIZED];
extern int sceKernelLockLwMutex(void *, int, void *);
extern int sceKernelUnlockLwMutex(void *, int);
extern unsigned sceSasGetPauseFlag(void);
extern int _sceSsVoice_noteOff(unsigned, int);
extern int _sceSsVoice_setSustain(unsigned, int, int);

int sceSsVoiceAllKeyOff(void)
{
    unsigned flags, i;
    int result, error;
    if (D_08A2C490 == -1)
        return 0x80450001;
    sceKernelLockLwMutex(D_08AF4A7C, 1, 0);
    result = 0;
    flags = sceSasGetPauseFlag();
    for (i = 0; i < 32; i++) {
        error = _sceSsVoice_setSustain(i, flags & 1, 0);
        if (error < 0 && error != 0x80450012)
            result = error;
        error = _sceSsVoice_noteOff(i, flags & 1);
        if (error < 0 && error != 0x80450012)
            result = error;
        flags >>= 1;
    }
    sceKernelUnlockLwMutex(D_08AF4A7C, 1);
    return result;
}
