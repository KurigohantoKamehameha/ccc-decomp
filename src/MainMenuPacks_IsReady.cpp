struct S1;
struct S1 { char pad0[0x208]; int f208; };
extern "C" int MainMenuPacks_IsReady(S1* p0){  return ((unsigned int)(p0->f208 ^ 0x4) < 1); }
