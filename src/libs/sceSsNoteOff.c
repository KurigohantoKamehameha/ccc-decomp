#include "game/unsized.h"
extern int D_08A2C490;
extern int D_08AF4A7C[UNSIZED];
extern int sceKernelLockLwMutex(void *, int, void *);
extern int sceKernelUnlockLwMutex(void *, int);
extern unsigned D_08AF4A78;
extern unsigned sceSasGetPauseFlag(void);
extern unsigned _sceSsVoice_getVoiceByMidi(unsigned char *, int);
extern int _sceSsVoice_noteOff(unsigned, int);

unsigned sceSsNoteOff(unsigned channel, unsigned note, int group)
{
    unsigned char event[2];
    unsigned flags, voices, i;
    unsigned mask, bit;
    if (D_08A2C490 == -1)
        return 0;
    if (channel >= 16 || note >= 0x80)
        return 0;
    event[0] = channel;
    event[1] = note;
    sceKernelLockLwMutex(D_08AF4A7C, 1, 0);
    flags = sceSasGetPauseFlag();
    voices = _sceSsVoice_getVoiceByMidi(event, group);
    bit = 1;
    mask = 0;
    for (i = 0; i < D_08AF4A78; i++) {
        if (voices == 0)
            break;
        if (voices & 1) {
            if (_sceSsVoice_noteOff(i, flags & 1) == 0)
                mask |= bit;
        }
        voices >>= 1;
        flags >>= 1;
        bit <<= 1;
    }
    sceKernelUnlockLwMutex(D_08AF4A7C, 1);
    return mask;
}
