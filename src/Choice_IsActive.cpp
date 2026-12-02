struct S1;
struct S1 { char pad0[0xB4]; int fB4; };
extern "C" S1* D_08A29550;
extern "C" int Choice_IsActive(void){ if (!(D_08A29550 == 0)) { return (D_08A29550->fB4 & 0x1); } return 0x1; }
