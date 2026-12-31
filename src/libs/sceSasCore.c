#include "game/addr.h"
#include "game/unsized.h"
extern int D_08AF5DF8; extern char D_08B6E6C0[UNSIZED];
int __sceSasCore(void*, void*);
int sceSasCore(void* out){ if (D_08AF5DF8 == 0) return 0x80420100; if (out == 0) return 0x80420005; if ((UAddr)out & 0x3f) return 0x80420005; return __sceSasCore(D_08B6E6C0, out); }
