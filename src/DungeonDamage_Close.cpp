#include "game/funcs.h"
struct B { char pad[0x44]; virtual ~B(); };
struct C : B { int f48; int f4C; struct E { int f50; int r[11]; } e[5]; };
extern "C" char D_08B64BB0[1], D_08B64980[1];
extern "C" C *g_DungeonDamage;
extern "C" void Mob_Delete(int);
extern "C" void DungeonDamage_Close(void){ if (g_DungeonDamage) { LayoutRes_Unload(0x3F); for (int i = 0; i < 5; i++) Mob_Delete(g_DungeonDamage->e[i].f50); TexBank_Free(0x3F); delete g_DungeonDamage; g_DungeonDamage = 0;  } }
