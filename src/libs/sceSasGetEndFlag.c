#include "game/unsized.h"
extern int D_08AF5DF8; extern char D_08B6E6C0[UNSIZED];
int __sceSasGetEndFlag(void*);
int sceSasGetEndFlag(void){ if (D_08AF5DF8 == 0) return 0; return __sceSasGetEndFlag(D_08B6E6C0); }
