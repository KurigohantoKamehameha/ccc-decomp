/* 0x0897C9E4 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
struct S { int f0,f4,f8; unsigned fC; int f10; char p[0x44]; int f58; };
void func_0897C9E4(struct S* s){ switch (s->fC) { case 0: case 3: break; case 2: if (s->f10 == 0) s->fC = 3; break; case 6: s->f58 = 0; s->f10 = 0; s->fC = 0; break; default: s->f10 = 0; s->fC = 0; break; } }
