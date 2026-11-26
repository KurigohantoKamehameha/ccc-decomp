/* 0x08973BC0 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
extern int D_08AF0F78; extern char D_08A222FC[1], D_08A22338[1]; void func_089848EC(int, const char*); void* func_08985340(int, int);
void* func_08973BC0(int n){ void* p; if (D_08AF0F78 == 0) { func_089848EC(0, D_08A222FC); return 0; } p = func_08985340(D_08AF0F78, n); if (p == 0) func_089848EC(0, D_08A22338); return p; }
