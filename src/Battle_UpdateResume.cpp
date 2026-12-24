extern "C" {
#include "game/battle.h"
}
extern "C" int BattleMem_Lock(void); extern "C" void BattleEffect_ReopenPacks(void); extern "C" void BattleUnit_RelocateModels(BattleUnit *); extern "C" void EffectSystem_PrepareModels(void); extern "C" void func_0896C314(void *);
extern "C" void Battle_UpdateResume(Battle *battle)
{
    switch (battle->resumeRequested) {
    case 1:
        if (BattleMem_Lock()) battle->resumeRequested++;
        break;
    case 2:
        BattleEffect_ReopenPacks();
        battle->resumeRequested++;
        break;
    case 3:
        if (!battle->resuming) {
            for (int i = 0; i < 4; i++) {
                BattleUnit *u = Battle_UnitAt(battle->units, i);
                if (u) BattleUnit_RelocateModels(u);
            }
            EffectSystem_PrepareModels();
            func_0896C314(0);
            battle->resuming = 1;
        }
        break;
    }
}
