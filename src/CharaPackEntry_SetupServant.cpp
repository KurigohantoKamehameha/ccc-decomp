#include "game/vec.h"
#include "game/actor.h"
#include "game/chara_pack_entry.h"
struct Eq;


struct GS { int f0, flags; char p[0x14]; int scene; };
extern "C" {
extern GS g_GameState;
extern float g_ResumePosX, D_08B29654, g_ResumePosZ;
extern int g_HasResumePoint;
void Actor_GetPos(Actor *, Vec3WA *); void Actor_SetPosVec(Actor *, const void *); void Actor_SetRotY(Actor *, float); void Actor_SetRotationVec(Actor *, const void *); float Actor_GetYaw(Actor *);
void *Chara_GetSlot(int); void *memcpy(void *, const void *, unsigned); Actor *Actor_FindByKind(int); void Actor_ResetAi(Actor *);
int func_0896B24C(int); float func_08988F74(float); float func_08988E4C(float); void Chara_FillMp(Actor *, int, int); void Chara_InitParams(Actor *, int, Eq *, int); void Chara_RecalcMaxMp(Actor *, int); void Actor_ShowByName(void *, int);
void CharaPackEntry_SetupServant(CharaPackInfo *s)
{
    if ((g_GameState.flags & 0x40) || func_0896B24C(g_GameState.scene)) {
        if (((Actor *)s->obj)) {
            Actor *o = 0;
            if (s->role == 1)
                o = Actor_FindByKind(0);
            else if (s->role == 3)
                o = Actor_FindByKind(2);
            if (o) {
                Vec3WA p;
                float yaw = Actor_GetYaw(o);
                if (s->role == 1 && (g_GameState.flags & 0x800) && g_HasResumePoint) {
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
                ((Actor *)s->obj)->leader = o;
                o->partner = ((Actor *)s->obj);
                Actor_SetPosVec(((Actor *)s->obj), &p);
                Actor_SetRotY(((Actor *)s->obj), yaw);
                ((Actor *)s->obj)->flags |= 0x10000;
                ((Actor *)s->obj)->f958 = 4;
            }
        }
        memcpy(s->name, Chara_GetSlot(s->secondaryId), 0x20);
        if (s->positionDirty)
            Actor_SetPosVec(((Actor *)s->obj), ((Vec3W *)&s->position));
        if (g_GameState.flags & 0x40)
            Chara_FillMp(((Actor *)s->obj), 1, 0);
        else
            Chara_FillMp(((Actor *)s->obj), 0, 0);
        if (((Actor *)s->obj)->id == 0x26) {
            ((Actor *)s->obj)->charaId = 0x40;
            Chara_InitParams(((Actor *)s->obj), 1, ((Eq *)((Actor *)s->obj)->data), 1);
            Chara_RecalcMaxMp(((Actor *)s->obj), 0);
            Chara_FillMp(((Actor *)s->obj), 1, 0);
        }
        ((Actor *)s->obj)->flags |= 0x801000;
        Actor_ResetAi(((Actor *)s->obj));
    } else {
        if (g_GameState.scene == 0x20 || g_GameState.scene == 0x21) {
            if (((Actor *)s->obj)) {
                Actor *o = 0;
                if (s->role == 1)
                    o = Actor_FindByKind(0);
                if (o) {
                    ((Actor *)s->obj)->leader = o;
                    o->partner = ((Actor *)s->obj);
                    ((Actor *)s->obj)->flags |= 0x10000;
                    ((Actor *)s->obj)->f958 = 4;
                }
                Chara_FillMp(((Actor *)s->obj), 0, 0);
                ((Actor *)s->obj)->flags |= 0x801000;
            }
        } else {
            void *q = Chara_GetSlot(s->secondaryId);
            Chara_FillMp(((Actor *)s->obj), 0, 0);
            if (q)
                Actor_ShowByName(q, 0);
        }
        memcpy(s->name, Chara_GetSlot(s->secondaryId), 0x20);
        if (s->positionDirty)
            Actor_SetPosVec(((Actor *)s->obj), ((Vec3W *)&s->position));
        if (s->rotationDirty)
            Actor_SetRotationVec(((Actor *)s->obj), ((Vec3W *)&s->rotation));
        g_GameState.flags &= ~0x800;
    }
}
}
