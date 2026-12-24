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

extern "C" void FieldScene_StartBattle(FieldScene *a0, Actor *a1, Actor *a2, int a3, int a4)
{
    if (a0->flags & 0x400) {
        return;
    }
    Sound_StopStream(g_Sound);
    ActorMgr_DeleteStepEffects();
    if (a2->fx) {
        FieldEffect_Delete();
        a2->fx = 0;
    }
    a0->battle.flags &= ~0x4200;
    a0->battle.turnLimit = 0;
    a0->battle.flags = a3 | a0->battle.flags;
    g_GameState.flags &= ~(GAME_BATTLE_PENDING | GAME_BATTLE_FADE);
    a0->battle.flags &= ~0x30000;
    if (!a4) {
        g_GameState.flags |= GAME_BATTLE_PENDING;
        a0->battle.flags |= 0x10000;
    } else {
        g_GameState.flags |= GAME_BATTLE_FADE;
        a0->battle.flags |= 0x20000;
    }
    FieldScene_ClearPadToggle(a0);
    if (a2->safeTime) {
        if ((*(int *)&a2->reactions) & 0x40) {
            a0->battle.flags |= 0x4000;
        } else {
            a0->battle.flags |= 0x200;
        }
    }
    a0->battle.battleId = -1;
    if (a1->partner) {
        a0->battle.unitParams[0] = (*(int *)&a1->partner->data);
        a0->battle.paramIds[0] = a1->partner->charaId;
        a0->battle.modelVariants[0] = a1->partner->modelVariant;
        a0->battle.costumes[0] = a1->partner->variant;
        a0->battle.slotIds[0] = a1->partner->id;
    }
    if (a2->partner) {
        a0->battle.unitParams[1] = (*(int *)&a2->partner->data);
        a0->battle.paramIds[1] = a2->partner->charaId;
        a0->battle.modelVariants[1] = a2->partner->modelVariant;
        a0->battle.costumes[1] = a2->partner->variant;
    } else {
        a0->battle.unitParams[1] = (*(int *)&a2->data);
        a0->battle.modelVariants[1] = a2->modelVariant;
        a0->battle.costumes[1] = a2->variant;
        if (a2->battleEnemyId != -1) {
            int r = CharaParam_FindIndex();
            a2->charaId = r;
            Chara_InitParams(a2, 1, 0, 0);
            int m = (*(int *)&a2->data);
            a0->battle.paramIds[1] = r;
            a0->battle.unitParams[1] = m;
            a0->battle.slotIds[1] = a2->battleEnemyId;
        } else {
            a0->battle.paramIds[1] = a2->charaId;
            a0->battle.slotIds[1] = a2->id;
        }
    }
    if (a1->leader) {
        a0->battle.unitParams[2] = (*(int *)&a1->leader->data);
        a0->battle.paramIds[2] = a1->leader->charaId;
        a0->battle.modelVariants[2] = a1->leader->modelVariant;
        a0->battle.costumes[2] = a1->leader->variant;
    } else if (a1->partner) {
        a0->battle.unitParams[2] = (*(int *)&a1->data);
        a0->battle.paramIds[2] = a1->charaId;
        a0->battle.modelVariants[2] = a1->modelVariant;
        a0->battle.costumes[2] = a1->variant;
    } else {
        a0->battle.unitParams[2] = 0;
        a0->battle.paramIds[2] = -1;
        a0->battle.modelVariants[2] = 1;
        a0->battle.costumes[2] = -1;
    }
    if (a2->leader) {
        a0->battle.unitParams[3] = (*(int *)&a2->leader->data);
        a0->battle.paramIds[3] = a2->leader->charaId;
        a0->battle.modelVariants[3] = a2->leader->modelVariant;
        a0->battle.costumes[3] = a2->leader->variant;
    } else if (a2->partner) {
        a0->battle.unitParams[3] = (*(int *)&a2->data);
        a0->battle.paramIds[3] = a2->charaId;
        a0->battle.modelVariants[3] = a2->modelVariant;
        a0->battle.costumes[3] = a2->variant;
    } else {
        a0->battle.unitParams[3] = 0;
        a0->battle.paramIds[3] = -1;
        a0->battle.modelVariants[3] = 1;
        a0->battle.costumes[3] = -1;
    }
    if (a4) {
        void *ev = (void *)(Event_Get());
        if (ev) {
            Event_ReleaseRes(ev);
        }
    }
    a0->battle.battleId = -1;
    a0->enemyRank = EnemyId_GetRank(a2->charaId, a2->id);
    a0->enemyKind = a2->kind;
    if (a1->kind == 0 || a1->kind == 1) {
        g_Save.battleCount++;
        g_Save.battleCount = g_Save.battleCount > 999999 ? 999999 : g_Save.battleCount;
    }
}
