struct S1;
struct S1 { char pad0[0x1C8]; int f1C8; int f1CC; int f1D0; };
extern "C" S1 D_08B6C790;
extern "C" void EffectContext_ClearCounters(void){ D_08B6C790.f1C8 = 0; D_08B6C790.f1CC = 0; D_08B6C790.f1D0 = 0; }
