#include "game/ref.h"

typedef struct { char p[0x1C]; REF(unsigned char) f1C; char q[0x34 - 0x20]; int f34; } S;
int func_0899CAD8(S* s){ int v = *s->f1C++; if (v & 0x80) { int c; v &= 0x7f; do { c = *s->f1C++; v = (v << 7) + (c & 0x7f); } while ((signed char)c < 0); } s->f34 = v; return 0; }
