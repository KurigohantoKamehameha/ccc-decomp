/* 0x0896EB90 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
struct S { int f0,f4,f8,fC,f10,f14,f18,f1C,f20; char* f24; int f28,f2C,f30,f34,f38,f3C; };
void func_0896EB90(struct S* s){ s->f18 = 0; s->f1C = 0; s->f20 = 0; if (s->f24) *s->f24 = 0; s->f28 = 0; s->fC = 0; s->f10 = 0; s->f2C = 0; s->f30 = 0; s->f3C = 0; s->f14 = 0; s->f38 = 0; s->f34 = 0; }
