#include "game/field_scene.h"
#include "game/actor_funcs.h"
#include "game/chara_param_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/save.h"
#include "game/game_flags.h"
#include "game/field_scene_funcs.h"
#include "game/enemy_id_funcs.h"
#include "game/chara_funcs.h"
#include "game/event_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

void FieldScene_StartBattle(FieldScene *fieldScene, Actor *player, Actor *enemy, int flags, int isEvent, float arg5)
{
    if (fieldScene->flags & 0x400) {
        return;
    }
    Sound_StopStream((Sound *)g_Sound);
    ActorMgr_DeleteStepEffects();
    if (enemy->fx) {
        FieldEffect_Delete((int)enemy->fx);
        enemy->fx = 0;
    }
    fieldScene->battle.flags &= ~0x4200;
    fieldScene->battle.turnLimit = 0;
    fieldScene->battle.flags = flags | fieldScene->battle.flags;
    g_GameState.flags &= ~(GAME_BATTLE_PENDING | GAME_BATTLE_FADE);
    fieldScene->battle.flags &= ~0x30000;
    if (!isEvent) {
        g_GameState.flags |= GAME_BATTLE_PENDING;
        fieldScene->battle.flags |= 0x10000;
    } else {
        g_GameState.flags |= GAME_BATTLE_FADE;
        fieldScene->battle.flags |= 0x20000;
    }
    FieldScene_ClearPadToggle(fieldScene);
    if (enemy->safeTime) {
        if ((*(int *)&enemy->reactions) & 0x40) {
            fieldScene->battle.flags |= 0x4000;
        } else {
            fieldScene->battle.flags |= 0x200;
        }
    }
    fieldScene->battle.battleId = -1;
    if (player->partner) {
        fieldScene->battle.unitParams[0] = (*(int *)&player->partner->data);
        fieldScene->battle.paramIds[0] = player->partner->charaId;
        fieldScene->battle.modelVariants[0] = player->partner->modelVariant;
        fieldScene->battle.costumes[0] = player->partner->variant;
        fieldScene->battle.slotIds[0] = player->partner->id;
    }
    if (enemy->partner) {
        fieldScene->battle.unitParams[1] = (*(int *)&enemy->partner->data);
        fieldScene->battle.paramIds[1] = enemy->partner->charaId;
        fieldScene->battle.modelVariants[1] = enemy->partner->modelVariant;
        fieldScene->battle.costumes[1] = enemy->partner->variant;
    } else {
        fieldScene->battle.unitParams[1] = (*(int *)&enemy->data);
        fieldScene->battle.modelVariants[1] = enemy->modelVariant;
        fieldScene->battle.costumes[1] = enemy->variant;
        if (enemy->battleEnemyId != -1) {
            int r = CharaParam_FindIndex(enemy->battleEnemyId);
            enemy->charaId = r;
            Chara_InitParams(enemy, 1, 0, 0);
            int m = (*(int *)&enemy->data);
            fieldScene->battle.paramIds[1] = r;
            fieldScene->battle.unitParams[1] = m;
            fieldScene->battle.slotIds[1] = enemy->battleEnemyId;
        } else {
            fieldScene->battle.paramIds[1] = enemy->charaId;
            fieldScene->battle.slotIds[1] = enemy->id;
        }
    }
    if (player->leader) {
        fieldScene->battle.unitParams[2] = (*(int *)&player->leader->data);
        fieldScene->battle.paramIds[2] = player->leader->charaId;
        fieldScene->battle.modelVariants[2] = player->leader->modelVariant;
        fieldScene->battle.costumes[2] = player->leader->variant;
    } else if (player->partner) {
        fieldScene->battle.unitParams[2] = (*(int *)&player->data);
        fieldScene->battle.paramIds[2] = player->charaId;
        fieldScene->battle.modelVariants[2] = player->modelVariant;
        fieldScene->battle.costumes[2] = player->variant;
    } else {
        fieldScene->battle.unitParams[2] = 0;
        fieldScene->battle.paramIds[2] = -1;
        fieldScene->battle.modelVariants[2] = 1;
        fieldScene->battle.costumes[2] = -1;
    }
    if (enemy->leader) {
        fieldScene->battle.unitParams[3] = (*(int *)&enemy->leader->data);
        fieldScene->battle.paramIds[3] = enemy->leader->charaId;
        fieldScene->battle.modelVariants[3] = enemy->leader->modelVariant;
        fieldScene->battle.costumes[3] = enemy->leader->variant;
    } else if (enemy->partner) {
        fieldScene->battle.unitParams[3] = (*(int *)&enemy->data);
        fieldScene->battle.paramIds[3] = enemy->charaId;
        fieldScene->battle.modelVariants[3] = enemy->modelVariant;
        fieldScene->battle.costumes[3] = enemy->variant;
    } else {
        fieldScene->battle.unitParams[3] = 0;
        fieldScene->battle.paramIds[3] = -1;
        fieldScene->battle.modelVariants[3] = 1;
        fieldScene->battle.costumes[3] = -1;
    }
    if (isEvent) {
        void *event = (void *)(Event_Get());
        if (event) {
            Event_ReleaseRes((Event *)event);
        }
    }
    fieldScene->battle.battleId = -1;
    fieldScene->enemyRank = EnemyId_GetRank(enemy->charaId, enemy->id);
    fieldScene->enemyKind = enemy->kind;
    if (player->kind == 0 || player->kind == 1) {
        g_Save.battleCount++;
        g_Save.battleCount = g_Save.battleCount > 999999 ? 999999 : g_Save.battleCount;
    }
}
