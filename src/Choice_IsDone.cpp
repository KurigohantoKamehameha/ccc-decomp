struct S1;
struct S1 { char pad0[0xB4]; int fB4; };
extern "C" S1* g_Choice;
extern "C" int Choice_IsDone(void){ if (!(g_Choice == 0)) { return (g_Choice->fB4 & 0x1); } return 0x1; }
