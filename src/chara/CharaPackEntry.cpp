#include "game/ref.h"
#include "game/addr.h"
#include "game/actor_flags.h"
#include "game/chara_pack_entry.h"
#include "game/actor_funcs.h"
#include "game/actor_kinds.h"
#include "game/area_funcs.h"
#include "game/area_shape_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/chara_ids.h"
#include "game/chara_pack_entry_funcs.h"
#include "game/chara_pack_entry_globals.h"
#include "game/chara_pack_funcs.h"
#include "game/design_data_funcs.h"
#include "game/design_parts.h"
#include "game/event_funcs.h"
#include "game/game_flags.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/save.h"
#include "game/save_globals.h"
#include "game/story_vars.h"
#include "game/var_funcs.h"
#include "game/vec.h"
#include "game/vec_ops.h"

using namespace vec_ops;

CharaPackInfo *CharaPackEntry_Ctor(CharaPackInfo *info)
{
    int invalid = -1;
    info->data = 0;
    info->obj = 0;
    info->role = invalid;
    info->position.x = 0;
    info->position.y = 0;
    info->position.z = 0;
    info->state = 0;
    info->side = invalid;
    info->id = invalid;
    info->secondaryId = invalid;
    info->linkId = invalid;
    info->paramIndex = invalid;
    info->costume = invalid;
    info->variant = 1;
    info->level = invalid;
    info->spawn = invalid;
    info->f98 = invalid;
    info->battleEnemyId = invalid;
    info->scriptMarker = invalid;
    info->params = 0;
    info->player = 0;
    info->quiet = 0;
    info->force = 0;
    info->ready = 0;
    info->positionDirty = 0;
    info->rotationDirty = 0;
    info->immediate = 0;
    info->fAF = 0;
    info->altData = 0;
    info->async = 0;
    memset(info->name, 0, 32);
    memset(info->alias, 0, 32);
    return info;
}

void CharaPackEntry_Dtor(CharaPackInfo *info, int flags)
{
    if (info == 0) {
        return;
    }
    info->ready = 0;
    info->positionDirty = 0;
    info->rotationDirty = 0;
    if ((flags & 1) == 0) {
        return;
    }
    Mem_Free(info);
}

void CharaPackEntry_Update(CharaPackInfo *info)
{
    switch (info->state) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        if (CharaPack_IsRequestComplete(info)) {
            if (!info->fAF)
                CharaPackEntry_CreateActor(info);
            info->state = 3;
        }
        break;
    case 3:
        break;
    case 4:
        break;
    }
}

void CharaPackEntry_Reload(CharaPackInfo *info)
{
    CharaPack_Request(info);
    info->state = 2;
}

void CharaPackEntry_SetAlias(CharaPackInfo *info, const char *alias)
{
    strcpy(info->alias, alias);
    if (info->obj)
        strcpy(info->obj->name, info->alias);
}

void CharaPackEntry_SaveTransform(CharaPackInfo *info)
{
    if (info->obj) {
        Vec3W copy;
        Vec3W *vector = (Vec3W *)Actor_BackupPos(info->obj);
        if (vector)
            copy = *vector;
        *(Vec3W *)&info->position = copy;
        vector = (Vec3W *)Actor_GetRotation(info->obj);
        if (vector)
            copy = *vector;
        *(Vec3W *)&info->rotation = copy;
    }
}

typedef struct Link {
    char p[0xC];
    REF(Actor) actor;
} Link;

void CharaPackEntry_SetupNpc(CharaPackInfo *info)
{
    if (info->obj) {
        Link *link;
        info->obj->flags |= (ACTOR_USES_AI | ACTOR_NO_FIELD_COLLISION | ACTOR_IMMOVABLE);
        if (g_GameState.flags & GAME_DUNGEON) {
            info->obj->flags &= ~ACTOR_NO_FIELD_COLLISION;
            if (CharaId_IsNpc(info->obj->id))
                info->obj->flags |= 0x10000000;
        }
        if (info->obj->id == 2)
            info->obj->flags &= ~ACTOR_NO_FIELD_COLLISION;
        if (info->obj->linkId != -1) {
            link = (Link *)AreaShape_FindById(info->obj->linkId);
            if (link)
                link->actor = info->obj;
        }
        const char *name = Chara_GetName(info->secondaryId);
        // Original bug: a name has 5 bytes, so the copy takes the next names with it.
        memcpy(info->name, name, 0x20);
        if (info->positionDirty)
            Actor_SetPosVec(info->obj, &info->position);
        if (info->rotationDirty)
            Actor_SetRotationVec(info->obj, &info->rotation);
        if (strlen(info->alias))
            strcpy(info->obj->name, info->alias);
        if (info->battleEnemyId != -1)
            info->obj->battleEnemyId = info->battleEnemyId;
        if (info->scriptMarker != -1)
            info->obj->scriptMarker = info->scriptMarker;
        Actor_ResetAi(info->obj);
    }
}

void CharaPackEntry_Setup(CharaPackInfo *request, int arg74, int arg78, int character, int kind, int arg80, Addr arg84,
    bool argA8, Addr argA4, int arg90, int arg98, int variant, int arg8C, int spawn, bool argA9, bool argAA,
    bool immediate, bool skipPack, bool argB0, bool argB1)
{
    request->side = arg74;
    request->id = arg78;
    request->secondaryId = character;
    request->role = kind;
    request->linkId = arg80;
    request->paramIndex = arg84;
    request->params = argA4;
    request->level = arg90;
    request->f98 = arg98;
    request->costume = variant;
    request->variant = arg8C;
    request->spawn = spawn;
    request->player = argA8;
    request->quiet = argA9;
    request->force = argAA;
    request->immediate = immediate;
    request->ready = skipPack;
    request->altData = argB0;
    request->async = argB1;
    switch (character) {
    case CHARA_SAKURA:
        request->costume = Var_Get(VAR_SAKURA_COSTUME);
        break;
    case CHARA_MAN:
    case CHARA_WOMAN:
        g_Save.playerOutfit = Var_Get(VAR_PLAYER_OUTFIT);
        request->costume = g_Save.playerOutfit;
        break;
    case CHARA_SABER:
    case CHARA_ARCHER:
    case CHARA_CASTER:
    case CHARA_GILGAMESH:
        g_Save.servantCostume = Var_Get(VAR_SERVANT_COSTUME);
        if (request->secondaryId == CHARA_GILGAMESH)
            g_Save.servantCostume = g_Save.servantCostume == 1 ? 0 : g_Save.servantCostume;
        g_Save.chosenServantCostume = g_Save.servantCostume;
        request->costume = g_Save.servantCostume;
        break;
    case CHARA_RIN:
        request->costume = Var_Get(VAR_RIN_COSTUME);
        break;
    case CHARA_RANI:
        request->costume = Var_Get(VAR_RANI_COSTUME);
        break;
    case CHARA_SHINJI:
        request->costume = Var_Get(VAR_SHINJI_COSTUME);
        break;
    case CHARA_LEO:
        request->costume = Var_Get(VAR_LEO_COSTUME);
        break;
    default:
        request->costume = -1;
        break;
    }
    if (!request->immediate) {
        if (!CharaPack_HasCharaId(request->secondaryId) && !request->ready) {
            CharaPack_Request(request);
            if (CharaPack_IsRequestComplete(request))
                CharaPackEntry_CreateActor(request);
            else
                request->state = 2;
        } else {
            if (Event_Get())
                CharaPackEntry_CreateActor(request);
            else
                request->state = 2;
        }
    } else {
        CharaPackEntry_CreateActor(request);
    }
    (*(int *)&request->data) = 1;
}

struct Eq;

void CharaPackEntry_SetupServant(CharaPackInfo *info)
{
    if ((g_GameState.flags & GAME_DUNGEON) || Area_UsesDungeonPaks(g_GameState.area)) {
        if (info->obj) {
            Actor *actor = 0;
            if (info->role == 1)
                actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
            else if (info->role == 3)
                actor = Actor_FindByKind(ACTOR_KIND_RIVAL_MASTER);
            if (actor) {
                Vec3WA position;
                float yaw = Actor_GetYaw(actor);
                if (info->role == 1 && (g_GameState.flags & GAME_RESUME_POSITION) && g_HasResumePoint) {
                    position.x = g_ResumePosX;
                    position.y = g_PartnerResumeY;
                    position.z = g_ResumePosZ;
                    g_HasResumePoint = 0;
                    g_GameState.flags &= ~GAME_RESUME_POSITION;
                } else {
                    Actor_GetPos(actor, &position);
                    position.x -= sinf(yaw) * 1.5f;
                    position.z -= cosf(yaw) * 1.5f;
                }
                info->obj->leader = actor;
                actor->partner = info->obj;
                Actor_SetPosVec(info->obj, &position);
                Actor_SetRotY(info->obj, yaw);
                info->obj->flags |= ACTOR_IS_PARTNER;
                info->obj->footprintDelay = 4;
            }
        }
        memcpy(info->name, Chara_GetName(info->secondaryId), 0x20);
        if (info->positionDirty)
            Actor_SetPosVec(info->obj, &info->position);
        if (g_GameState.flags & GAME_DUNGEON)
            Chara_FillMp(info->obj, 1, 0);
        else
            Chara_FillMp(info->obj, 0, 0);
        if (info->obj->id == CHARA_ELIZABETH_PARTNER) {
            info->obj->charaId = 0x40;
            Chara_InitParams(info->obj, 1, info->obj->data, 1);
            Chara_RecalcMaxMp(info->obj, 0);
            Chara_FillMp(info->obj, 1, 0);
        }
        info->obj->flags |= (ACTOR_USES_AI | ACTOR_ALWAYS_ACTIVE);
        Actor_ResetAi(info->obj);
    } else {
        if (g_GameState.area == 0x20 || g_GameState.area == 0x21) {
            if (info->obj) {
                Actor *actor = 0;
                if (info->role == 1)
                    actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
                if (actor) {
                    info->obj->leader = actor;
                    actor->partner = info->obj;
                    info->obj->flags |= ACTOR_IS_PARTNER;
                    info->obj->footprintDelay = 4;
                }
                Chara_FillMp(info->obj, 0, 0);
                info->obj->flags |= (ACTOR_USES_AI | ACTOR_ALWAYS_ACTIVE);
            }
        } else {
            const char *name = Chara_GetName(info->secondaryId);
            Chara_FillMp(info->obj, 0, 0);
            if (name)
                Actor_ShowByName(name, 0);
        }
        memcpy(info->name, Chara_GetName(info->secondaryId), 0x20);
        if (info->positionDirty)
            Actor_SetPosVec(info->obj, &info->position);
        if (info->rotationDirty)
            Actor_SetRotationVec(info->obj, &info->rotation);
        g_GameState.flags &= ~GAME_RESUME_POSITION;
    }
}

void CharaPackEntry_CreateActor(CharaPackInfo *info)
{
    info->obj = Chara_LoadModel(info->side, info->id, info->secondaryId, info->linkId, info->paramIndex, info->player,
        info->params, info->level, info->f98, info->costume, info->variant, info->quiet, info->force, info->altData,
        info->async);
    switch (info->role) {
    case 0:
    case 2:
        if (info->obj)
            CharaPackEntry_SetupMaster(info);
        break;
    case 1:
    case 3:
        if (info->obj)
            CharaPackEntry_SetupServant(info);
        break;
    case 4:
        if (info->obj)
            CharaPackEntry_SetupNpc(info);
        break;
    }
    info->ready = 1;
    info->state = 3;
}

inline const char *GetName(CharaPackInfo *info)
{
    return Chara_GetName(info->secondaryId);
}

void CharaPackEntry_SetupMaster(CharaPackInfo *info)
{
    void *design = (void *)BgField_GetDesign();
    info->obj->flags |= (ACTOR_ALWAYS_ACTIVE | ACTOR_IS_MASTER);
    if (info->role == 2)
        info->obj->flags |= ACTOR_USES_AI;
    if (info->role == 0 && ((g_GameState.flags) & GAME_RESUME_POSITION)) {
        Pos3W pos;
        float x = g_Save.resumeX, y = g_Save.resumeY;
        Pos3W *pPtr = &pos;
        pPtr->x = x;
        float z = g_Save.resumeZ;
        pPtr->y = y;
        pos.z = z;
        Actor_SetPosVec(info->obj, pPtr);
        Actor_SetRotY(info->obj, g_Save.resumeYaw);
    } else if (design) {
        int id = g_GameState.entryPoint;
        if (info->spawn != -1)
            id = info->spawn;
        DesignMarker *marker = (DesignMarker *)DesignData_FindStartMarker((DesignData *)design, id);
        if (marker) {
            Actor_SetPosVec(info->obj, marker);
            Actor_SetRotY(info->obj, marker->rotation.y);
        } else {
            Pos3W z(0, 0, 0);
            Actor_SetPosVec(info->obj, &z);
            Actor_SetRotY(info->obj, 0);
        }
    }
    const void *src = GetName(info);
    memcpy(info->name, src, 0x20);
    if (info->positionDirty)
        Actor_SetPosVec(info->obj, &info->position);
    if (info->rotationDirty)
        Actor_SetRotationVec(info->obj, &info->rotation);
    if (info->role == 0) {
        Actor *actor = Actor_FindByKind(ACTOR_KIND_SERVANT);
        if (actor) {
            actor->leader = info->obj;
            info->obj->partner = actor;
            actor->flags |= ACTOR_IS_PARTNER;
        }
    } else if (info->role == 2) {
        Actor *actor = Actor_FindByKind(ACTOR_KIND_RIVAL_SERVANT);
        if (actor) {
            actor->leader = info->obj;
            info->obj->partner = actor;
            actor->flags |= ACTOR_IS_PARTNER;
        }
    }
    Actor_SyncLookAt(info->obj);
    info->obj->footprintDelay = 4;
    if ((g_GameState.flags) & GAME_DUNGEON) {
        Pos3W pos;
        Actor_GetPos(info->obj, &pos);
        BgField_UpdateCurrentVisibility(&pos);
    }
    Actor_ResetAi(info->obj);
}
