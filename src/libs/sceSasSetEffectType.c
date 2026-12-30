#include "game/unsized.h"
extern int D_08AF5DF8;
extern char D_08B6E6C0[UNSIZED];
extern int __sceSasGetOutputmode(void *);
extern int __sceSasRevType(void *, int);

static inline int getOutputmode(void)
{
    if (D_08AF5DF8 != 1)
        return 0x80420100;
    return __sceSasGetOutputmode(D_08B6E6C0);
}

int sceSasSetEffectType(int type)
{
    if (D_08AF5DF8 == 0)
        return 0x80420100;
    if (getOutputmode() == 1)
        return 0x80420024;
    return __sceSasRevType(D_08B6E6C0, type);
}
