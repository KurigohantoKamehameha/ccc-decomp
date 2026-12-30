#include "game/unsized.h"
extern int D_08AF5DF8; extern char D_08B6E6C0[UNSIZED];
int __sceSasSetKeyOff(void*, int);
int sceSasSetKeyOff(int a0){ if (D_08AF5DF8 == 0) return 0x80420100; return __sceSasSetKeyOff(D_08B6E6C0, a0); }
