struct S1;
struct S1 { char pad0[0x4]; signed char flags; };
extern "C" S1 g_ScreenBreak;
extern "C" void ScreenBreak_FadeOut(void){ if ((g_ScreenBreak.flags & 0x1) == 0) { return; } g_ScreenBreak.flags = (g_ScreenBreak.flags | 0x8); return; }
