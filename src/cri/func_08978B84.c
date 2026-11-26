/* 0x08978B84 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -fno-strict-aliasing. */
typedef int (*F)(int, long long*); struct S { char p[0x34]; F f34; };
int func_08978B84(struct S* s, int a, long long* out){ *out = -1; if (s->f34 == 0) return -1; return s->f34(a, out); }
