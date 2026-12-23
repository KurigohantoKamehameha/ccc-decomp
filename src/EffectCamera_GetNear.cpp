struct S1;
struct S1 { char pad0[0x68]; float f68; };
extern "C" S1* g_Camera;
extern "C" float EffectCamera_GetNear(void){ if (!(g_Camera == 0)) { return g_Camera->f68; } return 0.0f; }
