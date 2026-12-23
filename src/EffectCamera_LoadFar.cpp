struct S2;
struct S1;
struct S2 { float f0; };
struct S1 { char pad0[0x6C]; float f6C; };
extern "C" S1* D_08A27468;
extern "C" float EffectCamera_LoadFar(S2* p0){ if (!(D_08A27468 == 0)) { p0->f0 = D_08A27468->f6C; } return p0->f0; }
