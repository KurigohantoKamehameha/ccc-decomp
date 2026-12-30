#include "game/unsized.h"
extern int D_08AF5DF8; extern char D_08B6E6C0[UNSIZED];
int __sceSasSetVoice(void*, int, int, int, int);
int sceSasSetVoice(int a0, int a1, int a2, int a3){ if (D_08AF5DF8 == 0) return 0x80420100; return __sceSasSetVoice(D_08B6E6C0, a0, a1, a2, a3); }
