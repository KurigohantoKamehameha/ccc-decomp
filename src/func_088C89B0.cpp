struct S1;
struct S1 { char pad0[0xA0]; int fA0; };
extern "C" S1* g_DayResult;
extern "C" int func_088C89B0(void){ if (g_DayResult == 0) { return 0; } return (g_DayResult->fA0 & 0x3); }
