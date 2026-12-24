#include "game/vec.h"
#include "game/actor.h"
#include "game/chara_pack_entry.h"
struct Eq;


struct GS { int pauseMode, flags; char p[0x14]; int scene; };
extern "C" {
extern GS g_GameState;
extern float g_ResumePosX, D_08B29654, g_ResumePosZ;
extern int g_HasResumePoint;
void Actor_GetPos(Actor *, Vec3WA *); void Actor_SetPosVec(Actor *, const void *); void Actor_SetRotY(Actor *, float); void Actor_SetRotationVec(Actor *, const void *); float Actor_GetYaw(Actor *);
void *Chara_GetSlot(int); void *memcpy(void *, const void *, unsigned); Actor *Actor_FindByKind(int); void Actor_ResetAi(Actor *);
int Area_UsesDungeonPaks(int); float func_08988F74(float); float func_08988E4C(float); void Chara_FillMp(Actor *, int, int); void Chara_InitParams(Actor *, int, Eq *, int); void Chara_RecalcMaxMp(Actor *, int); void Actor_ShowByName(void *, int);
void CharaPackEntry_SetupServant(CharaPackInfo *info)
{
    if ((g_GameState.flags & 0x40) || Area_UsesDungeonPaks(g_GameState.scene)) {
        if (((Actor *)info->obj)) {
            Actor *o = 0;
            if (info->role == 1)
                o = Actor_FindByKind(0);
            else if (info->role == 3)
                o = Actor_FindByKind(2);
            if (o) {
                Vec3WA p;
                float yaw = Actor_GetYaw(o);
                if (info->role == 1 && (g_GameState.flags & 0x800) && g_HasResumePoint) {
                    p.x = g_ResumePosX;
                    p.y = D_08B29654;
                    p.z = g_ResumePosZ;
                    g_HasResumePoint = 0;
                    g_GameState.flags &= ~0x800;
                } else {
                    Actor_GetPos(o, &p);
                    p.x -= func_08988F74(yaw) * 1.5f;
                    p.z -= func_08988E4C(yaw) * 1.5f;
                }
                ((Actor *)info->obj)->leader = o;
                o->partner = ((Actor *)info->obj);
                Actor_SetPosVec(((Actor *)info->obj), &p);
                Actor_SetRotY(((Actor *)info->obj), yaw);
                ((Actor *)info->obj)->flags |= 0x10000;
                ((Actor *)info->obj)->footprintDelay = 4;
            }
        }
        memcpy(info->name, Chara_GetSlot(info->secondaryId), 0x20);
        if (info->positionDirty)
            Actor_SetPosVec(((Actor *)info->obj), ((Vec3W *)&info->position));
        if (g_GameState.flags & 0x40)
            Chara_FillMp(((Actor *)info->obj), 1, 0);
        else
            Chara_FillMp(((Actor *)info->obj), 0, 0);
        if (((Actor *)info->obj)->id == 0x26) {
            ((Actor *)info->obj)->charaId = 0x40;
            Chara_InitParams(((Actor *)info->obj), 1, ((Eq *)((Actor *)info->obj)->data), 1);
            Chara_RecalcMaxMp(((Actor *)info->obj), 0);
            Chara_FillMp(((Actor *)info->obj), 1, 0);
        }
        ((Actor *)info->obj)->flags |= 0x801000;
        Actor_ResetAi(((Actor *)info->obj));
    } else {
        if (g_GameState.scene == 0x20 || g_GameState.scene == 0x21) {
            if (((Actor *)info->obj)) {
                Actor *o = 0;
                if (info->role == 1)
                    o = Actor_FindByKind(0);
                if (o) {
                    ((Actor *)info->obj)->leader = o;
                    o->partner = ((Actor *)info->obj);
                    ((Actor *)info->obj)->flags |= 0x10000;
                    ((Actor *)info->obj)->footprintDelay = 4;
                }
                Chara_FillMp(((Actor *)info->obj), 0, 0);
                ((Actor *)info->obj)->flags |= 0x801000;
            }
        } else {
            void *q = Chara_GetSlot(info->secondaryId);
            Chara_FillMp(((Actor *)info->obj), 0, 0);
            if (q)
                Actor_ShowByName(q, 0);
        }
        memcpy(info->name, Chara_GetSlot(info->secondaryId), 0x20);
        if (info->positionDirty)
            Actor_SetPosVec(((Actor *)info->obj), ((Vec3W *)&info->position));
        if (info->rotationDirty)
            Actor_SetRotationVec(((Actor *)info->obj), ((Vec3W *)&info->rotation));
        g_GameState.flags &= ~0x800;
    }
}
}
