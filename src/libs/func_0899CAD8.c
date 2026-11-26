/* 0x0899CAD8 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0 -frename-registers. */
typedef struct { char p[0x1C]; unsigned char* f1C; char q[0x34 - 0x20]; int f34; } S;
int func_0899CAD8(S* s){ int v = *s->f1C++; if (v & 0x80) { int c; v &= 0x7f; do { c = *s->f1C++; v = (v << 7) + (c & 0x7f); } while ((signed char)c < 0); } s->f34 = v; return 0; }
