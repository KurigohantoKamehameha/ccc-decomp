#include "game/funcs.h"
#include "game/field_scene.h"
#include "game/actor_funcs.h"
#include "game/save.h"
#include "game/game_flags.h"
extern "C" {
extern void *g_Sound;
extern void Sound_StopStream(void *);
extern void FieldEffect_Delete(void);
extern void FieldScene_ClearPadToggle(FieldScene *);
extern int CharaParam_FindIndex(void);
extern void Chara_InitParams(Actor *, int, int, int);
extern void Event_ReleaseRes(void *);
extern int EnemyId_GetRank(int, int);
}

extern "C" void FieldScene_StartBattle(FieldScene *fieldScene, Actor *actor, Actor *actor2, int a3, int a4, float arg5)
{
    if (fieldScene->flags & 0x400) {
        return;
    }
    Sound_StopStream(g_Sound);
    ActorMgr_DeleteStepEffects();
    if (actor2->fx) {
        FieldEffect_Delete();
        actor2->fx = 0;
    }
    fieldScene->battle.flags &= ~0x4200;
    fieldScene->battle.turnLimit = 0;
    fieldScene->battle.flags = a3 | fieldScene->battle.flags;
    g_GameState.flags &= ~(GAME_BATTLE_PENDING | GAME_BATTLE_FADE);
    fieldScene->battle.flags &= ~0x30000;
    if (!a4) {
        g_GameState.flags |= GAME_BATTLE_PENDING;
        fieldScene->battle.flags |= 0x10000;
    } else {
        g_GameState.flags |= GAME_BATTLE_FADE;
        fieldScene->battle.flags |= 0x20000;
    }
    FieldScene_ClearPadToggle(fieldScene);
    if (actor2->safeTime) {
        if ((*(int *)&actor2->reactions) & 0x40) {
            fieldScene->battle.flags |= 0x4000;
        } else {
            fieldScene->battle.flags |= 0x200;
        }
    }
    fieldScene->battle.battleId = -1;
    if (actor->partner) {
        fieldScene->battle.unitParams[0] = (*(int *)&actor->partner->data);
        fieldScene->battle.paramIds[0] = actor->partner->charaId;
        fieldScene->battle.modelVariants[0] = actor->partner->modelVariant;
        fieldScene->battle.costumes[0] = actor->partner->variant;
        fieldScene->battle.slotIds[0] = actor->partner->id;
    }
    if (actor2->partner) {
        fieldScene->battle.unitParams[1] = (*(int *)&actor2->partner->data);
        fieldScene->battle.paramIds[1] = actor2->partner->charaId;
        fieldScene->battle.modelVariants[1] = actor2->partner->modelVariant;
        fieldScene->battle.costumes[1] = actor2->partner->variant;
    } else {
        fieldScene->battle.unitParams[1] = (*(int *)&actor2->data);
        fieldScene->battle.modelVariants[1] = actor2->modelVariant;
        fieldScene->battle.costumes[1] = actor2->variant;
        if (actor2->battleEnemyId != -1) {
            int r = CharaParam_FindIndex();
            actor2->charaId = r;
            Chara_InitParams(actor2, 1, 0, 0);
            int m = (*(int *)&actor2->data);
            fieldScene->battle.paramIds[1] = r;
            fieldScene->battle.unitParams[1] = m;
            fieldScene->battle.slotIds[1] = actor2->battleEnemyId;
        } else {
            fieldScene->battle.paramIds[1] = actor2->charaId;
            fieldScene->battle.slotIds[1] = actor2->id;
        }
    }
    if (actor->leader) {
        fieldScene->battle.unitParams[2] = (*(int *)&actor->leader->data);
        fieldScene->battle.paramIds[2] = actor->leader->charaId;
        fieldScene->battle.modelVariants[2] = actor->leader->modelVariant;
        fieldScene->battle.costumes[2] = actor->leader->variant;
    } else if (actor->partner) {
        fieldScene->battle.unitParams[2] = (*(int *)&actor->data);
        fieldScene->battle.paramIds[2] = actor->charaId;
        fieldScene->battle.modelVariants[2] = actor->modelVariant;
        fieldScene->battle.costumes[2] = actor->variant;
    } else {
        fieldScene->battle.unitParams[2] = 0;
        fieldScene->battle.paramIds[2] = -1;
        fieldScene->battle.modelVariants[2] = 1;
        fieldScene->battle.costumes[2] = -1;
    }
    if (actor2->leader) {
        fieldScene->battle.unitParams[3] = (*(int *)&actor2->leader->data);
        fieldScene->battle.paramIds[3] = actor2->leader->charaId;
        fieldScene->battle.modelVariants[3] = actor2->leader->modelVariant;
        fieldScene->battle.costumes[3] = actor2->leader->variant;
    } else if (actor2->partner) {
        fieldScene->battle.unitParams[3] = (*(int *)&actor2->data);
        fieldScene->battle.paramIds[3] = actor2->charaId;
        fieldScene->battle.modelVariants[3] = actor2->modelVariant;
        fieldScene->battle.costumes[3] = actor2->variant;
    } else {
        fieldScene->battle.unitParams[3] = 0;
        fieldScene->battle.paramIds[3] = -1;
        fieldScene->battle.modelVariants[3] = 1;
        fieldScene->battle.costumes[3] = -1;
    }
    if (a4) {
        void *ev = (void *)(Event_Get());
        if (ev) {
            Event_ReleaseRes(ev);
        }
    }
    fieldScene->battle.battleId = -1;
    fieldScene->enemyRank = EnemyId_GetRank(actor2->charaId, actor2->id);
    fieldScene->enemyKind = actor2->kind;
    if (actor->kind == 0 || actor->kind == 1) {
        g_Save.battleCount++;
        g_Save.battleCount = g_Save.battleCount > 999999 ? 999999 : g_Save.battleCount;
    }
}
