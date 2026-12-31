#include "game/ref.h"
#include "game/unsized.h"
struct Voice {
    unsigned char index;
    signed char state;
    char pad02[2];
    int height;
    char pad08[8];
    int f10;
    int f14;
    int sustain;
    char pad1C[0x38];
    int group;
    char pad58[4];
    unsigned char status, note;
    char pad5E[10];
};

extern int D_08A2C494;
extern unsigned D_08AF4EC0;
extern struct Voice D_08AF4ED4[];
extern REF(struct Voice) D_08AF5CF8[];
extern unsigned D_08AF4ECC;
extern unsigned D_08AF5BD4;
extern int D_08AF5BD8[UNSIZED];
extern const char D_08A212FC[];
extern void func_0899E288(struct Voice *);
extern int sceKernelCreateLwMutex(void *, const char *, int, int, void *);

int _sceSsVoice_init(unsigned count)
{
    unsigned i;
    int result;
    D_08A2C494 = -1;
    if (count - 1 >= 32)
        return 0x8045000A;
    D_08AF4EC0 = count;
    for (i = 0; i < D_08AF4EC0; i++) {
        D_08AF4ED4[i].state = 5;
        D_08AF4ED4[i].sustain = 0;
        D_08AF4ED4[i].height = 0;
        func_0899E288(&D_08AF4ED4[i]);
        D_08AF4ED4[i].index = i;
        D_08AF5CF8[i] = &D_08AF4ED4[i];
    }
    D_08AF4ECC = D_08AF4EC0;
    result = sceKernelCreateLwMutex(D_08AF5BD8, D_08A212FC, 0, 0, 0);
    if (result < 0)
        return result;
    D_08A2C494 = 0;
    D_08AF5BD4 = 0;
    return 0;
}
