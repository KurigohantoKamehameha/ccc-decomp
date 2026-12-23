#include "game/funcs.h"
extern "C" int g_Sound;
extern "C" char D_08B6C740[];
extern "C" int Frame_End();
extern "C" int func_08912F08(int);
extern "C" int memset(void*, int, int);
extern "C" int Movie_Shutdown();
extern "C" int Frame_Begin();
extern "C" int func_089158C4(int p0){ Frame_End(); if (!(g_Sound == 0)) { func_08912F08(g_Sound); } memset((&D_08B6C740), 0, 0x8); Movie_Init(p0); Movie_Shutdown(); Frame_Begin(); return 0x1; }
