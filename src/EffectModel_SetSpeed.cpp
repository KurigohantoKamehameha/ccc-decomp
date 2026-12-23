struct S1;
struct S2;
struct S1 { char pad0[0x4]; S2* f4; };
struct S2 { char pad0[0x110]; float f110; char pad114[0x3C]; float f150; char pad154[0x64]; float f1B8; };
extern "C" void EffectModel_SetSpeed(S1* p0, float x0){ if (p0 == 0) { return; } p0->f4->f110 = (x0 * 2.0f); p0->f4->f150 = (x0 * 2.0f); p0->f4->f1B8 = (x0 * 2.0f); return; }
