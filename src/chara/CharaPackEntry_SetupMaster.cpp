#include "game/chara_funcs.h"
#include "game/design_parts.h"
#include "game/actor_kinds.h"
#include "game/actor_funcs.h"
#include "game/save.h"
#include "game/chara_pack_entry.h"
#include "game/vec_ops.h"
#include "game/game_flags.h"
#include "game/bg_field_funcs.h"
#include "game/chara_pack_entry_funcs.h"
#include "game/design_data_funcs.h"
#include "game/libc_funcs.h"

using namespace vec_ops;

extern "C" {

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
}
