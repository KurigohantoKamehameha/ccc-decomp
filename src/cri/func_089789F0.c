/* 0x089789F0 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -fno-strict-aliasing. */
typedef int (*F)(int, long long*); struct S { char p[0x14]; F f; };
int func_089789F0(struct S* s, int a, long long* o){ F f; *o = -1; f = s->f; if (f == 0) return -1; return f(a, o); }
