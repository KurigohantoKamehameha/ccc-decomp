/* 0x08978050 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
struct E { int f0, f4, f8, fC, f10, f14; }; struct S { char p[0x238]; int f238; struct E* f23C; };
void func_08978050(struct S* s){ struct E* e = s->f23C; int i; if (e == 0) return; for (i = 0; i < s->f238; i++, e++) { if (e->f10 & 0x40000000) continue; e->fC = 0; } }
