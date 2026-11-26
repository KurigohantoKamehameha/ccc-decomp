/* 0x08978B14 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
typedef int (*F)(int, long long, long long, int, long long); struct S { char p[40]; F f; };
int func_08978B14(struct S* s, int a, long long b, long long c, int d, long long e){ if (s->f == 0) return -1; return s->f(a, b, c, d, e); }
