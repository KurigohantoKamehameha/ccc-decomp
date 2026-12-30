#include "game/unsized.h"
extern int D_08AF5DF8;
extern char D_08B6E6C0[UNSIZED];
extern int __sceSasInit(void *, int, int, int, int);
extern int __sceSasSetPitch(void *, int, int);
extern int __sceSasSetSimpleADSR(void *, int, int, int);
extern int __sceSasSetVolume(void *, int, int, int, int, int);

static inline int setPitch(int voice, int pitch)
{
    if (D_08AF5DF8 == 0)
        return 0x80420100;
    if (pitch == 0)
        return 0x80420012;
    return __sceSasSetPitch(D_08B6E6C0, voice, pitch);
}

static inline int setSimpleADSR(int voice, int a, int b)
{
    if (D_08AF5DF8 == 0)
        return 0x80420100;
    return __sceSasSetSimpleADSR(D_08B6E6C0, voice, a, b);
}

static inline int setVolume(int voice, int a, int b, int c, int d)
{
    if (D_08AF5DF8 == 0)
        return 0x80420100;
    return __sceSasSetVolume(D_08B6E6C0, voice, a, b, c, d);
}

int sceSasInitWithGrain(int grain)
{
    int i, result;
    if (D_08AF5DF8 != 0)
        return 0x80420101;
    result = __sceSasInit(D_08B6E6C0, grain, 32, 0, 44100);
    if (result != 0)
        return result;
    for (i = 0; i < 32; i++) {
        setPitch(i, 0x1000);
        setSimpleADSR(i, 0xF, 0x5FC0);
        setVolume(i, 0, 0, 0, 0);
    }
    D_08AF5DF8 = 1;
    return 0;
}
