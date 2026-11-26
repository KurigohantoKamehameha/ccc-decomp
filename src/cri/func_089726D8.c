/* 0x089726D8 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { int f0; struct S* f4; struct S* f8; }; int func_089720F8(struct S*, int);
struct S* func_089726D8(struct S* s, int k){ while (s) { struct S* r; if (func_089720F8(s, k)) return s; if (s->f8) { r = func_089726D8(s->f8, k); if (r) return r; } s = s->f4; } return 0; }
