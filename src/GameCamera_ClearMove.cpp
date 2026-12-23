struct S1;
struct S1 { char pad0[0x4D0]; int f4D0; char pad4D4[0x8]; unsigned char f4DC; };
extern "C" void GameCamera_ClearMove(S1* p0){ p0->f4DC = 0; p0->f4D0 = 0; }
