struct S1;
struct S1 { char pad0[0xA80]; int fA80; char padA84[0x4C]; unsigned char fAD0; char padAD1[0x3]; float fAD4; };
extern "C" void func_0880A710(S1* p0){ p0->fAD0 = 0; p0->fAD4 = 0.0f; p0->fA80 = (p0->fA80 & -4); }
