#include "game/actor.h"
#include "game/battle_unit.h"
#include "game/layout.h"
#include "game/motion_set.h"

extern "C" {
extern void MotionPak_Release(void *), MotionSet_SetPak(MotionSet *, int, void *),
    BattleUnit_DeleteEffects(BattleUnit *, int), EffectSystem_RemovePack(void *), File_Free(void *);
extern void Layout_Release(Layout *), TexBank_Free(int), ResTable_Remove(int), LayoutRes_Unload(int),
    Sound_StopVoice(void *, int, void *), ObjFile_ReleaseByFlags(int, void *);
extern void *g_Sound;

void BattleUnit_ReleaseHougu(BattleUnit *unit)
{
    if (((MotionSet *)unit->actor->motionSet)->paks[3]) {
        MotionPak_Release(((MotionSet *)unit->actor->motionSet)->paks[3]);
        MotionSet_SetPak(((MotionSet *)unit->actor->motionSet), 3, 0);
        ((MotionSet *)unit->actor->motionSet)->paks[3] = 0;
    }
    if (unit->houguPack) {
        BattleUnit_DeleteEffects(unit, 1);
        EffectSystem_RemovePack((void *)unit->houguPack);
        File_Free((void *)unit->houguPack);
        unit->houguPack = 0;
    }
    if (unit->kind == 0x12 || unit->kind == 0x21) {
        Layout_Release((Layout *)unit->layout);
        TexBank_Free(0x1F7);
        ResTable_Remove(0x7D1);
        LayoutRes_Unload(0x7D9);
        Sound_StopVoice(g_Sound, 1, 0);
    }
    ObjFile_ReleaseByFlags(0x200, 0);
    Actor *actor = unit->actor;
    unit->active = 0;
    Model *model = &actor->model;
    model->motion = 0;
    model->nextMotion = 0;
}
}
