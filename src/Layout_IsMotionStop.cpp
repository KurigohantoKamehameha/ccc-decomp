struct S1;
struct S2;
struct S1 { S2* f0; };
struct S2 { int f0; };
extern "C" int Layout_IsMotionStop(S1* p0){ if (p0->f0 == 0) { return 0; } if ((p0->f0->f0 & 0x2) == 0) { return 0; } return 0x1; }
