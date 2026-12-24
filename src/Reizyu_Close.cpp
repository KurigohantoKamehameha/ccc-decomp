struct S1;
struct S1 { char pad0[0x34]; unsigned char f34; };
extern "C" S1* g_Reizyu;
extern "C" void Reizyu_Close(void){ if (!(g_Reizyu == 0)) { g_Reizyu->f34 = 0x1; } g_Reizyu = 0; return; }
