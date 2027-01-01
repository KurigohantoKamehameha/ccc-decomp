#include "game/addr.h"

struct S { char p[0x5C]; int f5C; char q[0x2C]; int f8C; char r[0x48]; int fD8; char t[0x20]; }; void func_089854E4(Addr); void func_08984448(int*); void func_08977314(Addr); void memset(void*, int, Addr);
void func_08977070(struct S* s){ if (s->fD8) { func_089854E4(s->fD8); s->fD8 = 0; } if (s->f8C) { func_08984448((int*)AS_POINTER(s->f8C)); s->f8C = 0; } if (s->f5C) { func_08977314(s->f5C); s->f5C = 0; } memset(s, 0, 0xFC); }
