struct S1;
struct S1 { int f0; };
extern "C" int BoneRef_IsValid(S1* p0){ if (p0 == 0) { return 0; } if (p0->f0 == 0) { return 0; } return 0x1; }
