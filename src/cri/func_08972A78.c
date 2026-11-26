/* 0x08972A78 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
void func_0896F42C(int*); int func_0896EB50(void); int func_08972B4C(int, int, int, int*, int, int*);
int func_08972A78(int a, int b, int* c, int* d){ if (d) *d = 0; if (c) func_0896F42C(c); if (func_0896EB50() != 0) return -1; return func_08972B4C(a, b, 0, c, 0, d); }
