/* 0x0896E918 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct E { int v[8]; }; extern struct E D_08A2B6DC[1]; extern char D_08A215D4[1]; void func_08984A78(int, const char*, int);
int func_0896E918(unsigned int i, struct E* out){ if (i >= 8) { func_08984A78(0, D_08A215D4, -2); return -2; } if (out) *out = D_08A2B6DC[i]; return 0; }
