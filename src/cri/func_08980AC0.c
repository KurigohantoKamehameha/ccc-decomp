/* 0x08980AC0 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
int func_089861CC(int, int); void func_08986264(int, int, int, int*);
int func_08980AC0(int a, int b, int c, int* out){ int st[8]; int i = func_089861CC(a, c); if (i < 0) { *out = -1; return 0; } func_08986264(a, b, i, st); *out = st[3]; return st[2]; }
