#include "game/unsized.h"
extern int D_08A2C490;
extern int D_08AF4A7C[UNSIZED];
extern int sceKernelLockLwMutex(void *, int, void *);
extern int sceKernelUnlockLwMutex(void *, int);
extern unsigned D_08AF4A78;
extern unsigned sceSasGetPauseFlag(void);
extern unsigned _sceSsVoice_getVoiceByChannel(unsigned, int);
extern int _sceSsVoice_setSustain(unsigned, int, int);

unsigned sceSsSetSustainHold(unsigned channel, unsigned sustain, int group)
{
    unsigned flags, voices, i;
    unsigned mask, bit;
    if (D_08A2C490 == -1)
        return 0;
    if (channel >= 16)
        return 0;
    if (sustain > 1)
        return 0;
    sceKernelLockLwMutex(D_08AF4A7C, 1, 0);
    voices = _sceSsVoice_getVoiceByChannel(channel, group);
    flags = sceSasGetPauseFlag();
    bit = 1;
    mask = 0;
    for (i = 0; i < D_08AF4A78; i++) {
        if (voices == 0)
            break;
        if (voices & 1) {
            if (_sceSsVoice_setSustain(i, flags & 1, sustain) == 0)
                mask |= bit;
        }
        voices >>= 1;
        flags >>= 1;
        bit <<= 1;
    }
    sceKernelUnlockLwMutex(D_08AF4A7C, 1);
    return mask;
}
