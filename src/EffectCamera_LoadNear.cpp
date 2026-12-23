struct S2;
struct S1;
struct S2 { float f0; };
struct S1 { char pad0[0x68]; float f68; };
extern "C" S1* g_Camera;
extern "C" float EffectCamera_LoadNear(S2* p0){ if (!(g_Camera == 0)) { p0->f0 = g_Camera->f68; } return p0->f0; }
