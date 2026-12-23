#include "game/dungeon_select.h"

struct PMF { short d; short i; void *f; };

extern "C" char D_089BC8C8[1];
extern "C" struct PMF D_089BC780;
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" void DungeonSelect_SetPhase(void *, int);
extern "C" int Pak_PendingCount(void);
extern "C" void DungeonSelect_SetState(void *, const struct PMF *, bool);
extern "C" void DungeonSelect_LoadPack(struct DungeonSelect *s){ switch (s->step) { case 0: Pak_Request(D_089BC8C8, 0, -1, 0, 0); DungeonSelect_SetPhase(s->state, 1); break; case 1: if (!Pak_PendingCount()) DungeonSelect_SetState(s->state, &D_089BC780, false); break; } }
