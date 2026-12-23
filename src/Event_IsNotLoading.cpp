struct S1;
struct S1 { int f0; };
extern "C" int Event_IsNotLoading(S1* p0){  return ((p0->f0 ^ 0x2) != 0); }
