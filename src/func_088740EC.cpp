struct S1;
struct S1 { char pad0[0x100]; int f100; };
extern "C" int func_088740EC(S1* p0){  return (p0->f100 != 0); }
