struct S1;
struct S1 { char pad0[0xA4]; int fA4; };
extern "C" S1* D_08A28B80;
extern "C" int func_08889600(void){ if (D_08A28B80 == 0) { return 0; } return (D_08A28B80->fA4 & 0x1); }
