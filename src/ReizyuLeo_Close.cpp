struct S1;
struct S1 { char pad0[0x34]; unsigned char f34; };
extern "C" S1* g_ReizyuLeo;
extern "C" void ReizyuLeo_Close(void){ if (!(g_ReizyuLeo == 0)) { g_ReizyuLeo->f34 = 0x1; } g_ReizyuLeo = 0; return; }
