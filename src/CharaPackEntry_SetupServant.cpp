#include "game/vec.h"
#include "game/actor.h"
struct Eq;

struct S { int f0; Actor *actor; char slot[0x40]; int kind; char p[4]; Vec3W pos, rot; char q[0xC]; int f7C; char r[0x2C]; unsigned char fAC, fAD; };
struct GS { int f0, flags; char p[0x14]; int scene; };
extern "C" {
extern GS g_GameState;
extern float g_ResumePosX, D_08B29654, g_ResumePosZ;
extern int g_HasResumePoint;
void Actor_GetPos(Actor *, Vec3WA *); void Actor_SetPosVec(Actor *, const void *); void Actor_SetRotY(Actor *, float); void Actor_SetRotationVec(Actor *, const void *); float Actor_GetYaw(Actor *);
void *Chara_GetSlot(int); void *memcpy(void *, const void *, unsigned); Actor *Actor_FindByKind(int); void Actor_ResetAi(Actor *);
int func_0896B24C(int); float func_08988F74(float); float func_08988E4C(float); void Chara_FillMp(Actor *, int, int); void Chara_InitParams(Actor *, int, Eq *, int); void Chara_RecalcMaxMp(Actor *, int); void Actor_ShowByName(void *, int);
void CharaPackEntry_SetupServant(S *s)
{
    if ((g_GameState.flags & 0x40) || func_0896B24C(g_GameState.scene)) {
        if (s->actor) {
            Actor *o = 0;
            if (s->kind == 1)
                o = Actor_FindByKind(0);
            else if (s->kind == 3)
                o = Actor_FindByKind(2);
            if (o) {
                Vec3WA p;
                float yaw = Actor_GetYaw(o);
                if (s->kind == 1 && (g_GameState.flags & 0x800) && g_HasResumePoint) {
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
                s->actor->leader = o;
                o->partner = s->actor;
                Actor_SetPosVec(s->actor, &p);
                Actor_SetRotY(s->actor, yaw);
                s->actor->flags |= 0x10000;
                s->actor->f958 = 4;
            }
        }
        memcpy(s->slot, Chara_GetSlot(s->f7C), 0x20);
        if (s->fAC)
            Actor_SetPosVec(s->actor, &s->pos);
        if (g_GameState.flags & 0x40)
            Chara_FillMp(s->actor, 1, 0);
        else
            Chara_FillMp(s->actor, 0, 0);
        if (s->actor->id == 0x26) {
            s->actor->charaId = 0x40;
            Chara_InitParams(s->actor, 1, ((Eq *)s->actor->data), 1);
            Chara_RecalcMaxMp(s->actor, 0);
            Chara_FillMp(s->actor, 1, 0);
        }
        s->actor->flags |= 0x801000;
        Actor_ResetAi(s->actor);
    } else {
        if (g_GameState.scene == 0x20 || g_GameState.scene == 0x21) {
            if (s->actor) {
                Actor *o = 0;
                if (s->kind == 1)
                    o = Actor_FindByKind(0);
                if (o) {
                    s->actor->leader = o;
                    o->partner = s->actor;
                    s->actor->flags |= 0x10000;
                    s->actor->f958 = 4;
                }
                Chara_FillMp(s->actor, 0, 0);
                s->actor->flags |= 0x801000;
            }
        } else {
            void *q = Chara_GetSlot(s->f7C);
            Chara_FillMp(s->actor, 0, 0);
            if (q)
                Actor_ShowByName(q, 0);
        }
        memcpy(s->slot, Chara_GetSlot(s->f7C), 0x20);
        if (s->fAC)
            Actor_SetPosVec(s->actor, &s->pos);
        if (s->fAD)
            Actor_SetRotationVec(s->actor, &s->rot);
        g_GameState.flags &= ~0x800;
    }
}
}
