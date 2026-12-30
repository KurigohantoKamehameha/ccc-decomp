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

void CharaPackEntry_Dtor(CharaPackInfo *info, int p1)
{
    if (info == 0) {
        return;
    }
    info->ready = 0;
    info->positionDirty = 0;
    info->rotationDirty = 0;
    if ((p1 & 1) == 0) {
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
        strcpy(((Actor *)info->obj)->name, info->alias);
}

void CharaPackEntry_SaveTransform(CharaPackInfo *info)
{
    if (info->obj) {
        Vec3W copy;
        Vec3W *vector = (Vec3W *)Actor_BackupPos((Actor *)info->obj);
        if (vector)
            copy = *vector;
        *(Vec3W *)&info->position = copy;
        vector = (Vec3W *)Actor_GetRotation((Actor *)info->obj);
        if (vector)
            copy = *vector;
        *(Vec3W *)&info->rotation = copy;
    }
}

typedef struct Link {
    char p[0xC];
    Actor *actor;
} Link;

void CharaPackEntry_SetupNpc(CharaPackInfo *info)
{
    if ((Actor *)info->obj) {
        Link *link;
        ((Actor *)info->obj)->flags |= 0x800140;
        if (g_GameState.flags & GAME_DUNGEON) {
            ((Actor *)info->obj)->flags &= ~0x100;
            if (CharaId_IsNpc(((Actor *)info->obj)->id))
                ((Actor *)info->obj)->flags |= 0x10000000;
        }
        if (((Actor *)info->obj)->id == 2)
            ((Actor *)info->obj)->flags &= ~0x100;
        if (((Actor *)info->obj)->linkId != -1) {
            link = (Link *)AreaShape_FindById(((Actor *)info->obj)->linkId);
            if (link)
                link->actor = ((Actor *)info->obj);
        }
        void *slot = (void *)Chara_GetSlot(info->secondaryId);
        memcpy(info->name, slot, 0x20);
        if (info->positionDirty)
            Actor_SetPosVec((Actor *)info->obj, &info->position);
        if (info->rotationDirty)
            Actor_SetRotationVec((Actor *)info->obj, &info->rotation);
        if (strlen(info->alias))
            strcpy(((Actor *)info->obj)->name, info->alias);
        if (info->battleEnemyId != -1)
            ((Actor *)info->obj)->battleEnemyId = info->battleEnemyId;
        if (info->scriptMarker != -1)
            ((Actor *)info->obj)->scriptMarker = info->scriptMarker;
        Actor_ResetAi((Actor *)info->obj);
    }
}

void CharaPackEntry_Setup(CharaPackInfo *request, int arg74, int arg78, int character, int kind, int arg80, int arg84,
    bool argA8, int argA4, int arg90, int arg98, int variant, int arg8C, int spawn, bool argA9, bool argAA,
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
    if ((((GameState *)&g_GameState)->flags & GAME_DUNGEON) ||
        Area_UsesDungeonPaks(((GameState *)&g_GameState)->area)) {
        if ((Actor *)info->obj) {
            Actor *actor = 0;
            if (info->role == 1)
                actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
            else if (info->role == 3)
                actor = Actor_FindByKind(ACTOR_KIND_RIVAL_MASTER);
            if (actor) {
                Vec3WA p;
                float yaw = Actor_GetYaw(actor);
                if (info->role == 1 && (((GameState *)&g_GameState)->flags & GAME_RESUME_POSITION) &&
                    g_HasResumePoint) {
                    p.x = g_ResumePosX;
                    p.y = D_08B29654;
                    p.z = g_ResumePosZ;
                    g_HasResumePoint = 0;
                    ((GameState *)&g_GameState)->flags &= ~GAME_RESUME_POSITION;
                } else {
                    Actor_GetPos(actor, &p);
                    p.x -= sinf(yaw) * 1.5f;
                    p.z -= cosf(yaw) * 1.5f;
                }
                ((Actor *)info->obj)->leader = actor;
                actor->partner = ((Actor *)info->obj);
                Actor_SetPosVec((Actor *)info->obj, &p);
                Actor_SetRotY((Actor *)info->obj, yaw);
                ((Actor *)info->obj)->flags |= 0x10000;
                ((Actor *)info->obj)->footprintDelay = 4;
            }
        }
        memcpy(info->name, Chara_GetSlot(info->secondaryId), 0x20);
        if (info->positionDirty)
            Actor_SetPosVec((Actor *)info->obj, (Vec3W *)&info->position);
        if (((GameState *)&g_GameState)->flags & GAME_DUNGEON)
            Chara_FillMp((Actor *)info->obj, 1, 0);
        else
            Chara_FillMp((Actor *)info->obj, 0, 0);
        if (((Actor *)info->obj)->id == CHARA_ELIZABETH_PARTNER) {
            ((Actor *)info->obj)->charaId = 0x40;
            Chara_InitParams((Actor *)info->obj, 1, ((Eq *)((Actor *)info->obj)->data), 1);
            Chara_RecalcMaxMp((Actor *)info->obj, 0);
            Chara_FillMp((Actor *)info->obj, 1, 0);
        }
        ((Actor *)info->obj)->flags |= 0x801000;
        Actor_ResetAi((Actor *)info->obj);
    } else {
        if (((GameState *)&g_GameState)->area == 0x20 || ((GameState *)&g_GameState)->area == 0x21) {
            if ((Actor *)info->obj) {
                Actor *actor = 0;
                if (info->role == 1)
                    actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
                if (actor) {
                    ((Actor *)info->obj)->leader = actor;
                    actor->partner = ((Actor *)info->obj);
                    ((Actor *)info->obj)->flags |= 0x10000;
                    ((Actor *)info->obj)->footprintDelay = 4;
                }
                Chara_FillMp((Actor *)info->obj, 0, 0);
                ((Actor *)info->obj)->flags |= 0x801000;
            }
        } else {
            void *q = (void *)Chara_GetSlot(info->secondaryId);
            Chara_FillMp((Actor *)info->obj, 0, 0);
            if (q)
                Actor_ShowByName((const char *)q, 0);
        }
        memcpy(info->name, Chara_GetSlot(info->secondaryId), 0x20);
        if (info->positionDirty)
            Actor_SetPosVec((Actor *)info->obj, (Vec3W *)&info->position);
        if (info->rotationDirty)
            Actor_SetRotationVec((Actor *)info->obj, (Vec3W *)&info->rotation);
        ((GameState *)&g_GameState)->flags &= ~GAME_RESUME_POSITION;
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

inline const Actor *Slot(CharaPackInfo *info)
{
    return Chara_GetSlot(info->secondaryId);
}

inline void Set(Pos3W *p, float x, float y, float z)
{
    p->x = x;
    p->y = y;
    p->z = z;
}

inline void Set2(Pos3W &p, const float &x, const float &y, const float &z)
{
    p.x = x;
    p.y = y;
    p.z = z;
}

inline void CopySlot(CharaPackInfo *info, void *d)
{
    const void *q = Chara_GetSlot(info->secondaryId);
    memcpy(d, q, 0x20);
}

void CharaPackEntry_SetupMaster(CharaPackInfo *info)
{
    void *m = (void *)BgField_GetDesign();
    ((Actor *)info->obj)->flags |= 0x5000;
    if (info->role == 2)
        ((Actor *)info->obj)->flags |= 0x800000;
    if (info->role == 0 && ((*(int *)&g_GameState.flags) & GAME_RESUME_POSITION)) {
        Pos3W p;
        float x = g_Save.resumeX, y = g_Save.resumeY;
        Pos3W *pPtr = &p;
        pPtr->x = x;
        float z = g_Save.resumeZ;
        pPtr->y = y;
        p.z = z;
        Actor_SetPosVec((Actor *)info->obj, pPtr);
        Actor_SetRotY((Actor *)info->obj, g_Save.resumeYaw);
    } else if (m) {
        int id = g_GameState.entryPoint;
        if (info->spawn != -1)
            id = info->spawn;
        DesignMarker *marker = (DesignMarker *)DesignData_FindStartMarker((DesignData *)m, id);
        if (marker) {
            Actor_SetPosVec((Actor *)info->obj, marker);
            Actor_SetRotY((Actor *)info->obj, marker->rotation.y);
        } else {
            Pos3W z(0, 0, 0);
            Actor_SetPosVec((Actor *)info->obj, &z);
            Actor_SetRotY((Actor *)info->obj, 0);
        }
    }
    const void *src = Slot(info);
    memcpy(info->name, src, 0x20);
    if (info->positionDirty)
        Actor_SetPosVec((Actor *)info->obj, (Vec3W *)&info->position);
    if (info->rotationDirty)
        Actor_SetRotationVec((Actor *)info->obj, (Vec3W *)&info->rotation);
    if (info->role == 0) {
        Actor *actor = Actor_FindByKind(ACTOR_KIND_SERVANT);
        if (actor) {
            actor->leader = ((Actor *)info->obj);
            ((Actor *)info->obj)->partner = actor;
            actor->flags |= ACTOR_IS_PARTNER;
        }
    } else if (info->role == 2) {
        Actor *actor = Actor_FindByKind(ACTOR_KIND_RIVAL_SERVANT);
        if (actor) {
            actor->leader = ((Actor *)info->obj);
            ((Actor *)info->obj)->partner = actor;
            actor->flags |= ACTOR_IS_PARTNER;
        }
    }
    Actor_SyncLookAt((Actor *)info->obj);
    ((Actor *)info->obj)->footprintDelay = 4;
    if ((*(int *)&g_GameState.flags) & GAME_DUNGEON) {
        Pos3W p;
        Actor_GetPos((Actor *)info->obj, &p);
        BgField_UpdateCurrentVisibility(&p);
    }
    Actor_ResetAi((Actor *)info->obj);
}
