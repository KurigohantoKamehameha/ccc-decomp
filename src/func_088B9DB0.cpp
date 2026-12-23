struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" int Mob_GetPartCount(int);
extern "C" int func_088B9DB0(S1* p0){ if (p0 == 0) { return 0; } int r0 = Mob_GetPartCount(p0->f4); return r0; }
