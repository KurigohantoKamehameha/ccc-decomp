/* 0x08972B10 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -fno-strict-aliasing. */
struct A { int f0, f4; long long f8; int f10; }; struct B { int f0; char p[4]; long long f8; char q[8]; int f18, f1C; };
void func_08972B10(struct A* a, struct B* b){ if (a->f0 == 0) return; b->f0 = a->f0; b->f18 = a->f4; b->f8 = a->f8; b->f1C = a->f10; }
