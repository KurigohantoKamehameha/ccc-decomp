#include "game/unit_events.h"
#include "game/actor.h"
extern "C" {
void BattleUnit_ReleaseHougu(BattleUnit *);
void BattleUnit_FreeCamBank(BattleUnit *);
void BattleUnit_DeleteAllEffects(BattleUnit *);
void EffectSystem_RemovePack(struct BattleFile *);
void File_Free(struct BattleFile *);
void List_ClearNoFail_0899FE98(List<BattleFilePtr> *);
void Actor_ShowWeapon(Actor *, int, int);
void Script_Dtor(void *, int);
void BattleUnit_DeleteProp(BattleUnit *);
void BattleProp_Dtor(int, int);
void Chara_ReleaseMotion(Actor *);
void Chara_ReleaseResources(Actor *, int);
}
extern "C" void BattleUnit_Release(BattleUnit *unit)
{
    BattleUnit_ReleaseHougu(unit);
    BattleUnit_FreeCamBank(unit);
    BattleUnit_DeleteAllEffects(unit);
    List<BattleFilePtr>::iterator it;
    it = unit->files.begin();
    while (it != unit->files.end()) {
        struct BattleFile *file = *it;
        EffectSystem_RemovePack(file);
        File_Free(file);
        it = unit->files.erase(it);
    }
    List_ClearNoFail_0899FE98(&unit->files);
    Actor_ShowWeapon(unit->actor, 0, 0);
    Actor_ShowWeapon(unit->actor, 1, 0);
    Actor_ShowWeapon(unit->actor, 2, 0);
    Actor_ShowWeapon(unit->actor, 3, 0);
    Actor_ShowWeapon(unit->actor, 4, 0);
    Actor_ShowWeapon(unit->actor, 5, 0);
    Actor_ShowWeapon(unit->actor, 6, 0);
    if (unit->script) {
        Script_Dtor(unit->script, 3);
        unit->script = 0;
    }
    BattleUnit_DeleteProp(unit);
    if (unit->prop) {
        BattleProp_Dtor(unit->prop, 3);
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
