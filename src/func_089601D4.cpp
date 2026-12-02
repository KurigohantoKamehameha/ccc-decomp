struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" int func_089601D4(S1* p0){  return ((p0->f4 & 0x2) != 0); }
