#include "game/unit_events.h"
#include "game/actor_funcs.h"
#include "game/battle_prop_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/chara_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/file_funcs.h"
#include "game/list_funcs.h"
#include "game/mem_funcs.h"
#include "game/script_funcs.h"

void BattleUnit_Release(BattleUnit *unit)
{
    BattleUnit_ReleaseHougu(unit);
    BattleUnit_FreeCamBank(unit);
    BattleUnit_DeleteAllEffects(unit);
    List<BattleFilePtr>::iterator it;
    it = unit->files.begin();
    while (it != unit->files.end()) {
        struct BattleFile *file = *it;
        EffectSystem_RemovePack((int)file);
        File_Free(file);
        it = unit->files.erase(it);
    }
    List_ClearNoFail_0899FE98((ListHead *)&unit->files);
    Actor_ShowWeapon(unit->actor, 0, 0);
    Actor_ShowWeapon(unit->actor, 1, 0);
    Actor_ShowWeapon(unit->actor, 2, 0);
    Actor_ShowWeapon(unit->actor, 3, 0);
    Actor_ShowWeapon(unit->actor, 4, 0);
    Actor_ShowWeapon(unit->actor, 5, 0);
    Actor_ShowWeapon(unit->actor, 6, 0);
    if (unit->script) {
        Script_Dtor((Script *)unit->script, 3);
        unit->script = 0;
    }
    BattleUnit_DeleteProp(unit);
    if (unit->prop) {
        BattleProp_Dtor((void *)unit->prop, 3);
        unit->prop = 0;
    }
    Chara_ReleaseMotion(unit->actor);
    if (unit->actor->skillTable) {
        Mem_Free(unit->actor->skillTable);
        unit->actor->skillTable = 0;
    }
    Chara_ReleaseResources(unit->actor, 0);
    unit->actor = 0;
}
