#include "game/unsized.h"
extern int D_08AF5DF8; extern char D_08B6E6C0[UNSIZED];
int __sceSasSetVolume(void*, int, int, int, int, int);
int sceSasSetVolume(int a0, int a1, int a2, int a3, int a4){ if (D_08AF5DF8 == 0) return 0x80420100; return __sceSasSetVolume(D_08B6E6C0, a0, a1, a2, a3, a4); }
