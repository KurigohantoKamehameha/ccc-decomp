#include "game/dungeon_hud.h"

extern "C" DungeonHud* g_DungeonHud;
extern "C" int DungeonHud_IsTalking(void){ if (!(g_DungeonHud == 0)) { if (!(g_DungeonHud->f13A4 == 0)) { return 0x1; } return g_DungeonHud->f1398; } return 0; }
