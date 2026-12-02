struct S1;
struct S1 { char pad0[0x54]; int f54; };
extern "C" S1 D_08AF5E18;
extern "C" void func_08807198(int p0){ if (p0 < 0) { return; } if ((p0 < 3) == 0) { return; } D_08AF5E18.f54 = p0; return; }
