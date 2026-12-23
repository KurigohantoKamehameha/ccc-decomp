struct S1;
struct S1 { char pad0[0x1F4]; int f1F4; };
extern "C" int FieldScene_HasNoFade(S1* p0){  return (p0->f1F4 < 1); }
