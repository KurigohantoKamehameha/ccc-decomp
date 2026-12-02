struct S1;
struct S1 { char pad0[0x68]; float f68; };
extern "C" S1* D_08A27468;
extern "C" float func_08940908(void){ if (!(D_08A27468 == 0)) { return D_08A27468->f68; } return 0.0f; }
