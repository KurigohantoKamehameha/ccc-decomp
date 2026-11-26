/* 0x08976124 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
struct P { int a, b, c; void* buf; int one; int zero; short x; }; int func_08976038(int, struct P*, int);
int func_08976124(int h, int a, int b, int c, int d){ struct P p; char buf[32]; p.a = a; p.b = b; p.c = c; p.buf = buf; p.one = 1; p.zero = 0; p.x = 0x4650; return func_08976038(h, &p, d); }
