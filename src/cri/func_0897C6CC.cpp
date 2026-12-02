struct S2;
struct S1;
struct S3;
struct S2 { int f0; };
struct S1 { char pad0[0x14]; int f14; int f18; };
struct S3 { int f0; };
extern "C" void func_0897C6CC(S1* p0, S2* p1, S3* p2){ if (!(p1 == 0)) { p1->f0 = p0->f14; } if (!(p2 == 0)) { p2->f0 = p0->f18; } return; }
