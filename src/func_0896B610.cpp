/* 0x0896B610 — matches SNC 1.2.7503.0 -O2 CPP. */
struct Sub { int f0; unsigned f4; };
struct X { char pad[0x160]; Sub s; };
extern "C" X *func_08967710(void);
inline Sub *sub(){ X *x = func_08967710(); return x ? &x->s : 0; }
extern "C" bool func_0896B610(void){ X *x = func_08967710(); if (x) { Sub *s = &x->s; if (s) return (s->f4 & 0x100000) != 0; } return false; }

