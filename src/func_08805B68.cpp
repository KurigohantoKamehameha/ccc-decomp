struct S1;
struct S1 { char pad0[0x28]; int f28; };
extern "C" S1 D_08B5D228;
extern "C" int func_08805B68(void){  return D_08B5D228.f28; }
