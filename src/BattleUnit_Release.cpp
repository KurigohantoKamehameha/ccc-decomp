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
extern "C" void BattleUnit_Release(BattleUnit *s)
{
    BattleUnit_ReleaseHougu(s);
    BattleUnit_FreeCamBank(s);
    BattleUnit_DeleteAllEffects(s);
    List<BattleFilePtr>::iterator it;
    it = s->files.begin();
    while (it != s->files.end()) {
        struct BattleFile *file = *it;
        EffectSystem_RemovePack(file);
        File_Free(file);
        it = s->files.erase(it);
    }
    List_ClearNoFail_0899FE98(&s->files);
    Actor_ShowWeapon(s->actor, 0, 0);
    Actor_ShowWeapon(s->actor, 1, 0);
    Actor_ShowWeapon(s->actor, 2, 0);
    Actor_ShowWeapon(s->actor, 3, 0);
    Actor_ShowWeapon(s->actor, 4, 0);
    Actor_ShowWeapon(s->actor, 5, 0);
    Actor_ShowWeapon(s->actor, 6, 0);
    if (s->script) {
        Script_Dtor(s->script, 3);
        s->script = 0;
    }
    BattleUnit_DeleteProp(s);
    if (s->prop) {
        BattleProp_Dtor(s->prop, 3);
        s->prop = 0;
    }
    Chara_ReleaseMotion(s->actor);
    if (s->actor->skillTable) {
        Mem_Free(s->actor->skillTable);
        s->actor->skillTable = 0;
    }
    Chara_ReleaseResources(s->actor, 0);
    s->actor = 0;
}
