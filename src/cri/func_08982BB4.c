/* 0x08982BB4 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
extern char D_08A24A68[1], D_08A24A70[1]; struct S { int f0,f4,f8,fC,f10,f14,f18; }; int func_08980A68(int, int, const char*); int func_08980A10(int, int, const char*);
int func_08982BB4(struct S* s, int* a, int* b, int n){ if (s->f18 < n) { *a = 0; *b = 0; return 0; } *a = func_08980A68(s->fC, n, D_08A24A68); *b = func_08980A10(s->fC, n, D_08A24A70); return 1; }
