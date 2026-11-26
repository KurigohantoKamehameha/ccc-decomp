/* 0x08973B44 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
extern char D_08A222D8[1]; void func_08984A78(int, const char*, int); int func_08974404(int); int func_08970E3C(int);
int func_08973B44(int id, int* out){ int b; if (out) *out = 0; b = func_08974404(id); if (b == 0 || out == 0) { func_08984A78(0, D_08A222D8, -2); return -2; } if (func_08970E3C(b)) *out = 1; return 0; }
