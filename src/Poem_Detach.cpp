struct S1;
struct S1 { char pad0[0x34]; unsigned char f34; };
extern "C" S1* g_PoemCurrent;
extern "C" void Poem_Detach(void){ if (!(g_PoemCurrent == 0)) { g_PoemCurrent->f34 = 0x1; } g_PoemCurrent = 0; return; }
