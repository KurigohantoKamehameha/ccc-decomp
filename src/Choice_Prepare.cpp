struct S1;
struct S1 { char pad0[0xBC]; int fBC; };
extern "C" S1* g_Choice;
extern "C" void Choice_Prepare(int p0){ if (g_Choice != 0) { g_Choice->fBC = p0; return; } return; }
