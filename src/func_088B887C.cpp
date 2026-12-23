struct S1;
struct S2;
struct S1 { S2* f0; };
struct S2 { char pad0[0x4]; int f4; };
extern "C" int Mob_NegatePriorities(int);
extern "C" void func_088B887C(S1* p0){ if (p0->f0 == 0) { return; } Mob_NegatePriorities(p0->f0->f4); return; }
