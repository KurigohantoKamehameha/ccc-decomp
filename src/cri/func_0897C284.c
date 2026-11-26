/* 0x0897C284 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
struct S { char p[0xA8]; int fA8; char q[8]; int fB4; char r[0x19]; char fD1; }; void func_0897C868(int); void func_0897BFD8(struct S*, int);
int func_0897C284(struct S* s){ if (s->fB4 == 1) { func_0897C868(s->fA8); s->fD1 = 1; } else func_0897BFD8(s, 0); return 0; }
