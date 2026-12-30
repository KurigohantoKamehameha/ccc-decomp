#include "game/unsized.h"
extern int D_08AF4A7C[UNSIZED];
extern int sceKernelLockLwMutex(void *, int, void *), sceKernelUnlockLwMutex(void *, int);
extern void _sceSsVoice_getNoteOnCommon(int, int *, int *, int *, int *, int *, int *, int *);
extern unsigned short sceSsNote2Pitch(unsigned short, short, unsigned short, short);

int _sceSsSndp_calcAddPitch(int voice, unsigned bend) {
    int up, down, note, fine, root, rootFine, base;
    int pitch;
    int from, to;
    int range, drop, cents;
    unsigned shift;

    sceKernelLockLwMutex(D_08AF4A7C, 1, 0);
    _sceSsVoice_getNoteOnCommon(voice, &up, &down, &note, &fine, &root, &rootFine, &base);
    if (bend > 0x2000) {
        pitch = 0;
        if (up != 0) {
            range = (bend - 0x2000) * up;
            shift = (unsigned)(range << 7) / 0x1FFF;
            shift = shift + fine * 127 / 100;
            from = sceSsNote2Pitch(root, rootFine * 127 / 100, note, fine * 127 / 100);
            to = sceSsNote2Pitch(root, rootFine * 127 / 100, note, shift);
            pitch = (unsigned)((to - from) * base) / 44100;
        }
    } else {
        pitch = 0;
        if (bend < 0x2000 && down != 0) {
            drop = (0x2000 - bend) * down * 128u / 0x2000;
            cents = drop;
            cents += fine * 127 / 100;
            from = sceSsNote2Pitch(root, rootFine * 127 / 100, note, fine * 127 / 100);
            to = sceSsNote2Pitch(root, rootFine * 127 / 100, note - cents / 128, cents / 128 * 128 - cents);
            pitch = -((unsigned)((from - to) * base) / 44100);
        }
    }
    sceKernelUnlockLwMutex(D_08AF4A7C, 1);
    return pitch;
}
