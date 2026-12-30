#include "game/unsized.h"
struct Voice {
    char f00;
    signed char state;
    char pad02[2];
    int height;
    char pad08[8];
    int f10;
    char pad14[0x40];
    int group;
    char pad58[4];
    unsigned char status, note;
    char pad5E[10];
};

extern int D_08A2C494;
extern int D_08AF4EC0;
extern struct Voice D_08AF4ED4[];
extern int D_08AF5BD4;
extern int D_08AF5BD8[UNSIZED];
extern void func_0899E5B8(void);
extern int sceKernelLockLwMutex(void *, int, void *);
extern int sceKernelUnlockLwMutex(void *, int);
extern int sceSasCore(void *);
extern int sceSasGetAllEnvelopeHeights(int *);

int _sceSsVoice_refresh(void *out)
{
    int heights[32];
    int result;
    if (D_08A2C494 == -1)
        return -1;
    func_0899E5B8();
    sceKernelLockLwMutex(D_08AF5BD8, 1, 0);
    result = sceSasCore(out);
    D_08AF5BD4 = 0;
    sceKernelUnlockLwMutex(D_08AF5BD8, 1);
    if (result < 0)
        return -1;
    sceSasGetAllEnvelopeHeights(heights);
    for (result = 0; result < D_08AF4EC0; result++)
        D_08AF4ED4[result].height = heights[result];
    return 0;
}
