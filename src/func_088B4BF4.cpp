struct S1;
struct S1 { char pad0[0x54]; int f54; };
extern "C" S1* D_08A291F8;
extern "C" int func_088B4BF4(void){ if (D_08A291F8 == 0) { return 0; } return (D_08A291F8->f54 & 0x1); }
