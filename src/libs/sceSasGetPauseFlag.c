#include "game/unsized.h"
extern int D_08AF5DF8; extern char D_08B6E6C0[UNSIZED];
int __sceSasGetPauseFlag(void*);
int sceSasGetPauseFlag(void){ if (D_08AF5DF8 == 0) return 0; return __sceSasGetPauseFlag(D_08B6E6C0); }
