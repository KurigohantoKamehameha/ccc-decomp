struct S1;
struct S1 { char pad0[0xA4]; int fA4; };
extern "C" S1* g_Logo;
extern "C" int Logo_IsDone(void){ if (g_Logo == 0) { return 0; } return (g_Logo->fA4 & 0x1); }
