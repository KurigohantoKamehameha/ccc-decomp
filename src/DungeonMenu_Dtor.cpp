#include "game/funcs.h"
#include "game/dungeon_menu.h"
extern "C" char D_08A2CC20[1];
extern "C" void func_0889C9E0(void *, int);
extern "C" void Layout_Dtor(void *, int);
extern "C" void DungeonMenu_Dtor(struct DungeonMenu *t, int f){ if (t) { t->vtable = D_08A2CC20; func_0889C9E0(t->f100, 2); Layout_Dtor(t->f50, 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
