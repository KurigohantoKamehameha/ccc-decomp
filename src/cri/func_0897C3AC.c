/* 0x0897C3AC — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
extern char D_08A23E28[1]; void func_08984A78(int, const char*, int); int func_0897C6FC(int); struct S { char p[0xA8]; int fA8; char q[8]; int fB4; };
int func_0897C3AC(struct S* s, int* out){ int dummy; int bad; if (out == 0) out = &dummy; *out = -1; bad = s == 0; if (bad) { func_08984A78(0, D_08A23E28, -2); return -2; } if (s->fB4 == 0) *out = 0; else *out = func_0897C6FC(s->fA8); return 0; }
