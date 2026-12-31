#include "game/addr.h"
#include "game/unsized.h"
extern int D_08AF5DF8; extern char D_08B6E6C0[UNSIZED];
int __sceSasGetAllEnvelopeHeights(void*, Addr);
int sceSasGetAllEnvelopeHeights(int a0){ if (D_08AF5DF8 == 0) return 0x80420100; return __sceSasGetAllEnvelopeHeights(D_08B6E6C0, a0); }
