struct S1;
struct S1 { char pad0[0x100]; int f100; };
extern "C" S1 D_08B6C790;
extern "C" int EffectContext_GetEffect(void){  return D_08B6C790.f100; }
