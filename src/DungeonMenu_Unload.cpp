#include "game/funcs.h"
struct B { char pad[0x44]; virtual ~B(); };
struct C : B { int f48; };
extern "C" C *g_DungeonMenu;
extern "C" void Mob_Delete(int);
extern "C" void DungeonMenu_Unload(void){ if (g_DungeonMenu) { LayoutRes_Unload(0x31); Mob_Delete(g_DungeonMenu->f48); delete g_DungeonMenu; g_DungeonMenu = 0; } }
