struct S1;
struct S1 { char pad0[0xB0]; int fB0; };
extern "C" S1* g_Choice;
extern "C" int Choice_IsActive(void){ if (g_Choice == 0) { return 0; } return ((unsigned int)(g_Choice->fB0 ^ 0xA) < 1); }
