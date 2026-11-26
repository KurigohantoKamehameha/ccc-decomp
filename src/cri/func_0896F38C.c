/* 0x0896F38C — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
struct S { int f0; struct S* f4; struct S* f8; }; typedef int (*F)(struct S*);
int func_0896F38C(struct S* s, F f){ int n = 0; while (s) { if (s->f8) func_0896F38C(s->f8, f); n += f(s); s = s->f4; } return n; }
