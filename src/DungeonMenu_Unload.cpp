#include "game/funcs.h"
struct B { char pad[0x44]; virtual ~B(); };
struct C : B { int f48; };
extern "C" C *D_08A293E8;
extern "C" void Mob_Delete(int);
extern "C" void DungeonMenu_Unload(void){ if (D_08A293E8) { LayoutRes_Unload(0x31); Mob_Delete(D_08A293E8->f48); delete D_08A293E8; D_08A293E8 = 0; } }
