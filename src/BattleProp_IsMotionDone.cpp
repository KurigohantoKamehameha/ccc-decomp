struct S1;
struct S2;
struct S1 { S2* f0; };
struct S2 { int f0; };
extern "C" int Model_IsMotionDone(int);
extern "C" int BattleProp_IsMotionDone(S1* p0){ if (p0->f0 == 0) { return 0; } if (p0->f0->f0 == 0) { return 0; } int r0 = Model_IsMotionDone(p0->f0->f0); return r0; }
