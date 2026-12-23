struct S1;
struct S1 { char pad0[0x558]; unsigned char f558; };
extern "C" void Install_SetParentalLevel(S1* p0, int p1){ p0->f558 = (p1 & 0xFFFF); }
