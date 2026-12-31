#include "game/ref.h"
#include "game/unsized.h"
struct Output { int f00, channel; };
extern int D_08AF35CC, D_08AF486C[3];
extern char D_08AF35D4[UNSIZED], D_08AF3644[UNSIZED], D_08AF4454[0x200], D_08AF4654[0x200];
extern REF(char) D_08AF4860;
extern REF(char) D_08AF4864;
extern struct Output D_08AF4854;
extern void *sceKernelMemset(void *, int, unsigned);
extern int sceAudioChReserve(int, int, int);
extern int sceAudioChRelease(int);

int sceWaveInit(void)
{
    int i;
    if (D_08AF35CC != 0)
        goto fail;
    D_08AF4864 = D_08AF35D4;
    D_08AF4860 = D_08AF3644;
    sceKernelMemset(D_08AF4454, 0, 0x200);
    sceKernelMemset(D_08AF4654, 0, 0x200);
    D_08AF4854.channel = sceAudioChReserve(-1, 0x1C0, 0);
    if (D_08AF4854.channel < 0)
        goto fail;
    for (i = 0; i < 3; i++) {
        D_08AF486C[i] = sceAudioChReserve(-1, 0x100, 0);
        if (D_08AF486C[i] < 0) {
            for (i--; i >= 0; i--)
                sceAudioChRelease(i);
            sceAudioChRelease(D_08AF4854.channel);
            goto fail;
        }
    }
    D_08AF35CC = 1;
    return 0;
fail:
    return 0x80440001;
}
