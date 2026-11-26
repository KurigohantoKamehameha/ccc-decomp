/* 0x0897E590 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
extern int D_08AF253C; extern char D_08A242A0[1], D_08A242AC[1]; void func_08984A78(int, const char*, int); void func_089848EC(int, const char*); int func_08984DC8(int, int);
int func_0897E590(int* out){ int h; if (out == 0) { func_08984A78(0, D_08A242A0, -2); return -2; } *out = 0; h = func_08984DC8(D_08AF253C, 0); if (h == 0) { func_089848EC(0, D_08A242AC); return -1; } *out = h; return 0; }
