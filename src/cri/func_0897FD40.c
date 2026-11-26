/* 0x0897FD40 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
struct S { char p[0x88]; int f88; char q[4]; int f90; char r[0x18]; char fAC; }; void func_08980050(int);
int func_0897FD40(struct S* s){ if (s->f90 == 1) { func_08980050(s->f88); s->fAC = 1; } else s->f90 = 0; return 0; }
