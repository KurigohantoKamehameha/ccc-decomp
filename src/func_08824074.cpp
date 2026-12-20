#include "game/save.h"
struct S1;
struct S1 { char pad0[0xCD6]; short fCD6; short fCD8; };
extern "C" void func_08824074(void){ g_Save.fCD8 = g_Save.fCD6; }
