/* 0x088FB558 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Removes an id from the 32-slot set (also clears the current id when it matches). */
struct S { int a8[0x20]; int f80; int pad84; int n88; int a8C[32]; };
extern "C" void func_088FB558(S* s, int v){ int i; for (i = 0; i < 32; i++) { if (s->a8C[i] == v) { s->a8C[i] = 0; if (s->f80 == v) s->f80 = 0; s->n88--; return; } } }
