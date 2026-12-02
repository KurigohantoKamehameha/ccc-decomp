struct S1;
struct S1 { char pad0[0xB8]; int fB8; };
extern "C" S1* D_08A29550;
extern "C" int Choice_ClearBg(void){ if (D_08A29550 == 0) { return 0; } return D_08A29550->fB8; }
