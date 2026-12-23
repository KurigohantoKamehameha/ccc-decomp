struct S1;
struct S1 { char pad0[0x4C]; int f4C; };
extern "C" S1* D_08A29438;
extern "C" void HuntingGet_SetFlag2(void){ if (D_08A29438 == 0) { return; } D_08A29438->f4C = (D_08A29438->f4C | 0x2); return; }
