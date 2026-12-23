struct S1;
struct S1 { char pad0[0x54]; int f54; };
extern "C" S1* g_HuntingGet;
extern "C" int HuntingGet_IsWaiting(void){ if (g_HuntingGet == 0) { return 0x1; } if (g_HuntingGet->f54 != 0xA) { return 0; } return 0x1; }
