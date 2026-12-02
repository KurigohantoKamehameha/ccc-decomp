struct S1;
struct S1 { char pad0[0x8]; int f8; };
extern "C" int Var_Get(int);
extern "C" int Flag_Set(int, int);
extern "C" void func_089688E8(S1* p0){ if ((p0->f8 & 0x1) == 0) { return; } int r0 = Var_Get(0); if (r0 != 0x83E) { return; } Flag_Set(0x1B3, 0x1); return; }
