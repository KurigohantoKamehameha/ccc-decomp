#include "game/vec.h"
#include "game/actor_funcs.h"
#include "game/chara_pack_entry.h"
#include "game/game_flags.h"
#include "game/area_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_pack_entry_funcs.h"
#include "game/libc_funcs.h"
#include "game/chara_pack_entry_globals.h"
#include "game/save_globals.h"
#include "game/save.h"
#include "game/chara_ids.h"
struct Eq;

struct GS {
    int pauseMode, flags;
    char p[0x14];
    int scene;
};

extern "C" {

void CharaPackEntry_SetupServant(CharaPackInfo *info)
{
    if ((((GS *)&g_GameState)->flags & GAME_DUNGEON) || Area_UsesDungeonPaks(((GS *)&g_GameState)->scene)) {
        if ((Actor *)info->obj) {
            Actor *o = 0;
            if (info->role == 1)
                o = Actor_FindByKind(0);
            else if (info->role == 3)
                o = Actor_FindByKind(2);
            if (o) {
                Vec3WA p;
                float yaw = Actor_GetYaw(o);
                if (info->role == 1 && (((GS *)&g_GameState)->flags & GAME_RESUME_POSITION) && g_HasResumePoint) {
                    p.x = g_ResumePosX;
                    p.y = D_08B29654;
                    p.z = g_ResumePosZ;
                    g_HasResumePoint = 0;
                    ((GS *)&g_GameState)->flags &= ~GAME_RESUME_POSITION;
                } else {
                    Actor_GetPos(o, &p);
                    p.x -= sinf(yaw) * 1.5f;
                    p.z -= cosf(yaw) * 1.5f;
                }
                ((Actor *)info->obj)->leader = o;
                o->partner = ((Actor *)info->obj);
                Actor_SetPosVec((Actor *)info->obj, &p);
                Actor_SetRotY((Actor *)info->obj, yaw);
                ((Actor *)info->obj)->flags |= 0x10000;
                ((Actor *)info->obj)->footprintDelay = 4;
            }
        }
        memcpy(info->name, Chara_GetSlot(info->secondaryId), 0x20);
        if (info->positionDirty)
            Actor_SetPosVec((Actor *)info->obj, (Vec3W *)&info->position);
        if (((GS *)&g_GameState)->flags & GAME_DUNGEON)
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
        if (((GS *)&g_GameState)->scene == 0x20 || ((GS *)&g_GameState)->scene == 0x21) {
            if ((Actor *)info->obj) {
                Actor *o = 0;
                if (info->role == 1)
                    o = Actor_FindByKind(0);
                if (o) {
                    ((Actor *)info->obj)->leader = o;
                    o->partner = ((Actor *)info->obj);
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
        ((GS *)&g_GameState)->flags &= ~GAME_RESUME_POSITION;
    }
}
}
