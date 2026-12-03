struct S1;
struct S1 { char pad0[0xB8]; int fB8; };
extern "C" S1* g_Choice;
extern "C" int Choice_ClearBg(void){ if (g_Choice == 0) { return 0; } return g_Choice->fB8; }
