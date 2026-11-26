/* 0x08978AD4 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -fno-strict-aliasing. */
typedef int (*F)(int, long long*); struct S { char p[36]; F f; };
int func_08978AD4(struct S* s, int a, long long* o){ *o = -1; if (s->f == 0) return -1; return s->f(a, o); }
