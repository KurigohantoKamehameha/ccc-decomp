#include "game/save.h"
struct S1;
struct S1 { char pad0[0xEF8]; int fEF8; int fEFC; int fF00; int fF04; };
extern "C" void Save_FillServantHpMp(void){ g_Save.servantHp = g_Save.servantMaxHp; g_Save.servantMp = g_Save.servantMaxMp; }
