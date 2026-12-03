struct O { char p[0x34]; unsigned char b; };
struct G2 { int a; unsigned int f; };
extern "C" O *D_08A28C40;
extern "C" struct G2 D_08B5D228;
extern "C" void func_0888EC3C(void){ if (D_08A28C40) { D_08A28C40->b = 1; D_08A28C40 = 0; } D_08B5D228.f &= ~0x100000; }
