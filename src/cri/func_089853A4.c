/* 0x089853A4 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S { char p[8]; void (*f8)(int, void*); int fC, f10; }; extern char D_08A25634[1]; void func_089848EC(int, const char*);
void func_089853A4(struct S* s, void* a){ if (s->f8 == 0) { func_089848EC(0, D_08A25634); return; } s->f8(s->fC, a); s->f10--; }
