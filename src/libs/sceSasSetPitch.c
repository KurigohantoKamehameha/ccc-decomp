#include "game/unsized.h"
extern int D_08AF5DF8; extern char D_08B6E6C0[UNSIZED];
int __sceSasSetPitch(void*, int, int);
int sceSasSetPitch(int v, int pitch){ if (D_08AF5DF8 == 0) return 0x80420100; if (pitch == 0) return 0x80420012; return __sceSasSetPitch(D_08B6E6C0, v, pitch); }
