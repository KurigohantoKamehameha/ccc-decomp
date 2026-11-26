/* 0x0897B318 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
extern char D_08A23A7C[1]; void func_08984A78(int, const char*, int); int func_08984348(void*, int); int func_0897B5BC(void*, int, int, int, int); struct S { char p[0xC4]; int lk; };
int func_0897B318(struct S* s, int a, int b, int c, int d){ int r; if (func_08984348(&s->lk, 1) == 1) { func_08984A78(0, D_08A23A7C, -4); return -4; } r = func_0897B5BC(s, a, b, c, d); func_08984348(&s->lk, 0); return r; }
