struct S1;
struct S1 { char pad0[0x430]; int f430; };
extern "C" void Battle_OnResume(S1* p0){ if (p0->f430 != 0) { return; } p0->f430 = 0x1; return; }
