#include "game/addr.h"
#include "game/unsized.h"
extern int D_08A2C490;
extern int D_08AF4A7C[UNSIZED];
extern int sceKernelLockLwMutex(void *, int, void *);
extern int sceKernelUnlockLwMutex(void *, int);
extern int func_0899BADC(int, int, int, int, int, int, int, Addr);

int sceSsNoteOnByTone(int bank, int tone, int key, int velocity, int pan)
{
    int result;
    sceKernelLockLwMutex(D_08AF4A7C, 1, 0);
    result = func_0899BADC(bank, tone, 0xFF, key, 0, 0, velocity, pan);
    sceKernelUnlockLwMutex(D_08AF4A7C, 1);
    return result;
}
