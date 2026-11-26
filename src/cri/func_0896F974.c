/* 0x0896F974 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
extern int D_08AF0D54, D_08AF0D5C; extern char D_08A21A60[1]; void func_08984A78(int, const char*, int); int func_0896EB50(void); void criCs_Enter(int); void criCs_Leave(int); int criFsBinder_Create(void);
int func_0896F974(int* out){ int b; if (out) *out = 0; if (func_0896EB50() != 0) return -1; if (out == 0) { func_08984A78(0, D_08A21A60, -2); return -2; } criCs_Enter(D_08AF0D5C); criCs_Enter(D_08AF0D54); b = criFsBinder_Create(); criCs_Leave(D_08AF0D54); criCs_Leave(D_08AF0D5C); *out = b; return b ? 0 : -1; }
