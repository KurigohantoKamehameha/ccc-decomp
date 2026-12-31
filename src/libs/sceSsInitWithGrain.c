#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
extern int D_08A2C490;
extern int D_08AF4A78;
extern int D_08AF4A7C[UNSIZED];
extern REF(void) D_08AF4878[0x80];
extern const char D_08A212E8[];
extern int sceKernelCreateLwMutex(void *, const char *, int, int, void *);
extern int sceKernelDeleteLwMutex(void *);
extern int sceSasInitWithGrain(int);
extern int func_0899C6D0(Addr);
extern int _sceSsVoice_init(int);
extern void func_0899C6BC(int, int);

int sceSsInitWithGrain(int voices, int grain)
{
    int i, j, result;
    result = sceKernelCreateLwMutex(D_08AF4A7C, D_08A212E8, 0, 0, 0);
    if (result < 0)
        return result;
    result = sceSasInitWithGrain(grain);
    if (result != 0)
        goto error;
    func_0899C6D0(grain);
    result = _sceSsVoice_init(voices);
    if (result != 0)
        goto error;
    for (j = 0; j < 0x80; j++)
        D_08AF4878[j] = 0;
    for (i = 0; i < 32; i++)
        func_0899C6BC(i, 0x7F);
    D_08AF4A78 = voices;
    D_08A2C490 = 0;
    return 0;
error:
    sceKernelDeleteLwMutex(D_08AF4A7C);
    D_08A2C490 = -1;
    return result;
}
