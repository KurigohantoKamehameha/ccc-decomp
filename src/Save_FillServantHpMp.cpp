#include "game/save.h"
struct S1;
struct S1 { char pad0[0xEF8]; int fEF8; int fEFC; int fF00; int fF04; };
extern "C" void Save_FillServantHpMp(void){ g_Save.fF00 = g_Save.fEF8; g_Save.fF04 = g_Save.fEFC; }
