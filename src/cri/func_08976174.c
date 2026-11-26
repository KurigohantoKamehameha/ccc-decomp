/* 0x08976174 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
struct P { int a, b, c; void* buf; int one; int f14; short x; }; int func_08975EF0(void*); int func_08976038(void*, struct P*, int);
int func_08976174(void* s, int a, int b, int c, int d){ struct P p; char buf[32]; int k = func_08975EF0(s); if (k != 1) return 0; p.a = a; p.b = b; p.c = 0; p.buf = buf; p.f14 = c; p.one = k; p.x = 0x4944; return func_08976038(s, &p, d); }
