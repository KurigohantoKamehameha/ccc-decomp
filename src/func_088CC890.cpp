struct S1;
struct S1 { char pad0[0xB0]; int fB0; };
extern "C" S1* D_08A29550;
extern "C" int func_088CC890(void){ if (D_08A29550 == 0) { return 0; } return ((unsigned int)(D_08A29550->fB0 ^ 0xA) < 1); }
