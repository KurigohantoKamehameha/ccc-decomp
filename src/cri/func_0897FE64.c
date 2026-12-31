#include "game/addr.h"

struct S { char p[0x28]; long long f28; char q[0x30]; }; void* memset(void*, int, Addr); extern long long D_08A2B7F0;
struct S* func_0897FE64(struct S* s){ memset(s, 0, 0x60); s->f28 = D_08A2B7F0; return s; }
