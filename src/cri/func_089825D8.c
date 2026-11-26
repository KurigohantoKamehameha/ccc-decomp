/* 0x089825D8 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
struct S { int f0; int f4; int f8; int fC; }; void func_08986F98(int);
void func_089825D8(struct S* s){ if (s->fC) { func_08986F98(s->fC); s->fC = 0; } if (s->f8) { func_08986F98(s->f8); s->f8 = 0; } if (s->f4) { func_08986F98(s->f4); s->f4 = 0; } }
