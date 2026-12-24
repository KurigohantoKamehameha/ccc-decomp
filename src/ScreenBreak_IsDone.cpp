struct S1;
struct S1 { char pad0[0x4]; signed char flags; };
extern "C" S1 g_ScreenBreak;
extern "C" int ScreenBreak_IsDone(void){  return ((unsigned int)(g_ScreenBreak.flags & 0x10) >> 4); }
