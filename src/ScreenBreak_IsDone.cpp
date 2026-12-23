struct S1;
struct S1 { char pad0[0x4]; signed char f4; };
extern "C" S1 D_08B6C970;
extern "C" int ScreenBreak_IsDone(void){  return ((unsigned int)(D_08B6C970.f4 & 0x10) >> 4); }
