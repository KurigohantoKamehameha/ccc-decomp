extern "C" int g_TitleAdvice;
extern "C" int Mem_New(int);
extern "C" int TitleAdvice_Ctor(int);
extern "C" void TitleAdvice_Open(void){ if (g_TitleAdvice != 0) { return; } int r0 = Mem_New(0x58); if (r0 == 0) { return; } TitleAdvice_Ctor(r0); return; }
