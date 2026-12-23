struct S1;
struct S1 { char pad0[0x100]; int f100; };
extern "C" S1 g_EffectContext;
extern "C" void EffectContext_SetEffect(int p0){ g_EffectContext.f100 = p0; }
