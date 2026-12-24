#include "game/save.h"
struct S1;
struct S1 { char pad0[0xCD6]; short fCD6; short fCD8; };
extern "C" void Save_FillMasterMp(void){ g_Save.masterMp = g_Save.masterMaxMp; }
