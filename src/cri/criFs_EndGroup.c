/* 0x0896E8A4 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
typedef void (*F)(int, int); extern F D_08AF0D04; extern char D_08A21578[1]; void func_08973068(int*, int*, int*); void func_08972F80(int, int); void func_089848EC(int, const char*);
int criFs_EndGroup(void){ struct { int a, b, c; } g; func_08973068(&g.a, &g.b, &g.c); if (g.a == 0) { func_089848EC(0, D_08A21578); return -1; } if (D_08AF0D04 != 0) D_08AF0D04(g.b, g.c); func_08972F80(0, 0); return 0; }
