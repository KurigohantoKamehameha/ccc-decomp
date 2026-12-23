struct S1;
struct S1 { char pad0[0x4C]; int f4C; };
extern "C" S1* g_HuntingGet;
extern "C" void HuntingGet_SetFlag2(void){ if (g_HuntingGet == 0) { return; } g_HuntingGet->f4C = (g_HuntingGet->f4C | 0x2); return; }
