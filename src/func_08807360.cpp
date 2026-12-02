struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" S1 D_08B5D228;
extern "C" void func_08807360(void){ D_08B5D228.f4 = (D_08B5D228.f4 | 0x8000000); }
