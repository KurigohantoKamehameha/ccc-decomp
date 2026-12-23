struct S1;
struct S1 { char pad0[0x50]; int f50; char pad54[0x4C]; float fA0; char padA4[0x49C]; float f540; };
extern "C" void GameCamera_SetRoll(S1* p0, float x0){ p0->fA0 = x0; p0->f540 = x0; p0->f50 = (p0->f50 | 0x2); }
