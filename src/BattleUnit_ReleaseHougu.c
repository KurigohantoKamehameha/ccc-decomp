#include "game/actor.h"
#include "game/battle_unit.h"
#include "game/layout.h"
typedef struct {
    char pad[0xC];
    void *animation;
} Chunk;
typedef struct {
    char pad[8];
    Chunk *chunk;
} Model;


extern void MotionPak_Release(void *), MotionSet_SetPak(Model *, int, void *), BattleUnit_DeleteEffects(BattleUnit *, int),
    EffectSystem_RemovePack(void *), File_Free(void *);
extern void Layout_Release(Layout *), TexBank_Free(int), ResTable_Remove(int), LayoutRes_Unload(int),
    Sound_StopVoice(void *, int, void *), ObjFile_ReleaseByFlags(int, void *);
extern void *g_Sound;
void BattleUnit_ReleaseHougu(BattleUnit *unit)
{
    if (((Model *)unit->actor->motionSet)->chunk->animation) {
        MotionPak_Release(((Model *)unit->actor->motionSet)->chunk->animation);
        MotionSet_SetPak(((Model *)unit->actor->motionSet), 3, 0);
        ((Model *)unit->actor->motionSet)->chunk->animation = 0;
    }
    if (unit->houguPack) {
        BattleUnit_DeleteEffects(unit, 1);
        EffectSystem_RemovePack(unit->houguPack);
        File_Free(unit->houguPack);
        unit->houguPack = 0;
    }
    if (unit->kind == 0x12 || unit->kind == 0x21) {
        Layout_Release(unit->layout);
        TexBank_Free(0x1F7);
        ResTable_Remove(0x7D1);
        LayoutRes_Unload(0x7D9);
        Sound_StopVoice(g_Sound, 1, 0);
    }
    ObjFile_ReleaseByFlags(0x200, 0);
    Actor *actor = unit->actor;
    unit->active = 0;
    int *fields = (int *)&actor->resource;
    fields[0x20] = 0;
    fields[0x21] = 0;
}
