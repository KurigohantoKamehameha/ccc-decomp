/* 0x0897C300 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
extern char D_08A23E1C[1]; void func_08984A78(int, const char*, int); struct S { char p[180]; int st; char q[25]; signed char fl; };
int func_0897C300(struct S* s, int* out){ int dummy; int v; int bad; if (out == 0) out = &dummy; *out = 3; bad = s == 0; if (bad) { func_08984A78(0, D_08A23E1C, -2); return -2; } v = s->st; if ((v == 2 || v == 3) && s->fl != 0) v = 0; *out = v; return 0; }
