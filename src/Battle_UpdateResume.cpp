extern "C" {
#include "game/battle.h"
}
extern "C" int BattleMem_Lock(void); extern "C" void BattleEffect_ReopenPacks(void); extern "C" void BattleUnit_RelocateModels(BattleUnit *); extern "C" void EffectSystem_PrepareModels(void); extern "C" void func_0896C314(void *);
extern "C" void Battle_UpdateResume(Battle *b){ switch (b->f430) { case 1: if (BattleMem_Lock()) b->f430++; break; case 2: BattleEffect_ReopenPacks(); b->f430++; break; case 3: if (!b->resuming) { for (int i = 0; i < 4; i++) { BattleUnit *u = Battle_UnitAt(b->units, i); if (u) BattleUnit_RelocateModels(u); } EffectSystem_PrepareModels(); func_0896C314(0); b->resuming = 1; } break; } }
