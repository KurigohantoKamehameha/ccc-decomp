struct S1;
struct S1 { char pad0[0x5E8]; unsigned char f5E8; };
extern "C" S1* D_08B65650;
extern "C" int MyRoom_IsReady(void){ if (D_08B65650 == 0) { return 0; } return D_08B65650->f5E8; }
