struct S1;
struct S1 { char pad0[0x4]; signed char f4; };
extern "C" S1 g_ScreenBreak;
extern "C" void ScreenBreak_FadeOut(void){ if ((g_ScreenBreak.f4 & 0x1) == 0) { return; } g_ScreenBreak.f4 = (g_ScreenBreak.f4 | 0x8); return; }
