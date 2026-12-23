struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" int BgField_IsHidden(S1* p0){  return ((p0->f4 & 0x2) != 0); }
