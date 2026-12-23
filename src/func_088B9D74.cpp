struct S1;
struct S2;
struct S1 { S2* f0; };
struct S2 { char pad0[0x4]; int f4; };
extern "C" int Mob_SetPartImage(int, int, int, int);
extern "C" void func_088B9D74(S1* p0, int p1, int p2){ if (p0->f0 == 0) { return; } if (p0->f0->f4 == 0) { return; } Mob_SetPartImage(p0->f0->f4, p1, 0, p2); return; }
