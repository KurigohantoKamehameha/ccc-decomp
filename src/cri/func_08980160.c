/* 0x08980160 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
struct S { int f0, f4, f8, fC; char p[0x30]; long long f40; };
void func_08980160(struct S* s){ if (s->f8 == 0) return; if (s->f8 == 1 || s->f8 == 5) { s->fC = 0; s->f8 = 0; return; } if (s->f8 == 7) { s->fC = 0; s->f8 = 0; return; } if (s->f8 == 6) { s->f40 = 0; s->fC = 0; s->f8 = 0; return; } if (s->f8 == 3) s->f8 = 4; if (s->f8 == 2 && s->fC == 0) s->f8 = 4; }
