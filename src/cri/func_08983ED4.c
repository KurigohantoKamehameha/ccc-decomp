/* 0x08983ED4 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
struct S { int f0, f4, f8; char* fC; char* f10; };
char* func_08983ED4(struct S* s, char* p){ if (s == 0 || p == 0) return 0; if (p < s->fC || s->f10 < p) return 0; return p; }
