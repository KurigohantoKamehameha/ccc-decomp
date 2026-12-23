struct S1;
struct S1 { char pad0[0x34]; unsigned char f34; };
extern "C" S1* g_AreaTitle;
extern "C" void AreaTitle_Close(void){ if (!(g_AreaTitle == 0)) { g_AreaTitle->f34 = 0x1; } g_AreaTitle = 0; return; }
