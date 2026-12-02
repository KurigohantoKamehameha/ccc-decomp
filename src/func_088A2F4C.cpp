struct S1;
struct S1 { char pad0[0x104]; int f104; };
extern "C" int func_088A2F4C(S1* p0){  return ((unsigned int)(p0->f104 ^ 0x4) < 1); }
