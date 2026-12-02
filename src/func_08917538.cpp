struct S1;
struct S1 { char pad0[0x1C]; int f1C; int f20; };
extern "C" int func_08917538(S1* p0){  return (p0->f20 - p0->f1C); }
