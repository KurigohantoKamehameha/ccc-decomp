#include "game/script_context.h"
#include "game/vec_copy.h"
#include "game/vec.h"
#include "game/script.h"
#include "game/field_obj.h"
#include "game/actor_funcs.h"
#include "game/actor_actions.h"

extern "C" ScriptContext g_ScriptContext;
extern "C" void Vfpu_Vec3Sub(Vec3Copy *, const Vec3WA *, const Vec3WA *);
extern "C" void Vfpu_Vec3Normalize(Vec3Copy *, const Vec3WA *);

inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3Copy r;
    Vfpu_Vec3Sub(&r, &a, &b);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void Normalize(Vec3WA &o, const Vec3WA &v)
{
    Vec3Copy r;
    Vfpu_Vec3Normalize(&r, &v);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

extern "C" void Chara_InitCommon(void);
extern "C" void Proc_UpdateInput(void);
extern "C" void Proc_UpdateAnimations(void);
extern "C" void Proc_UpdatePositions(void);
extern "C" void Proc_UpdateCollisions(void);
extern "C" void Proc_Render3D(void);
extern "C" void *Chara_LoadModel(
    void *, void *, int, int, int, int, void *, short, void *, int, int, void *, void *, void *, void *);
extern "C" void Chara_SetHp(Actor *p, int a);
extern "C" void Chara_SetMp(Actor *p, int a);
extern "C" int Chara_GetHp(Actor *p);
extern "C" int Chara_GetMp(Actor *p);
extern "C" int GameState_NextSerial(void);
extern "C" int Item_GetScriptIndex(int a, int b);
extern "C" int EnemyId_GetRank(int a, int b);
extern "C" void Player_UseItem(int a, int b);
extern "C" void Player_UseSkill(int a, int b);
extern "C" float sceVfpuScalarAtan2(float a, float b);
extern "C" short SkillData_Get18(int a);
extern "C" void *BgField_GetCollisionList(float f);
extern "C" int CollisionGroup_RayCast(void *a, Vec3WA *b, Vec3WA *c, int d, Vec3WA *e, Vec3WA *f, int g);
extern "C" FieldObj *FieldObj_FindNearest(Vec3WA *p, int a, int b, int c);
extern "C" int AreaShape_RemoveGroup(void *a, int b);
extern "C" void DungeonDamage_Show(Vec3WA *p, int a, int b, int c, int d);
extern "C" int CharaId_GetBase(int a);
extern "C" int FieldEffect_Attach(Actor *p, int a, int b, int c, float f);
extern "C" void Chara_SetTaskEnabled(unsigned char a);
#define PL (((Actor *)g_ScriptContext.actor))

inline int PickId(int k)
{
    int id = 0x11F4004;
    if (k == 0x61 || k == 0x70)
        id = 0x11F4005;
    return id;
}

inline void SetMotionPaused(Actor *actor, bool paused)
{
    actor->model.motionPaused = paused;
}

inline void GetNodeR(Actor *t, int k, Vec3WA &o, float a, float b, float c)
{
    Actor_ResolvePosition(t, k, &o, a, b, c);
}

inline float Arg(Script *s, int k)
{
    return ((float *)s->pc)[k];
}

extern "C" int *ScriptOp_Proc(Script *s)
{
    int *a;
    int *b;
    int *c;
    int *d;
    float *fb;
    int r;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        Chara_InitCommon();
        s->pc += 1;
        break;
    case 1:
        Proc_UpdateInput();
        s->pc += 1;
        break;
    case 2:
        Proc_UpdateAnimations();
        s->pc += 1;
        break;
    case 3:
        Proc_UpdatePositions();
        s->pc += 1;
        break;
    case 4:
        Proc_UpdateCollisions();
        s->pc += 1;
        break;
    case 5:
        Proc_Render3D();
        s->pc += 1;
        break;
    case 6:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        Chara_LoadModel((void *)*a, (void *)*b, *c, -1, -1, 1, 0, 1, 0, -1, 1, 0, 0, 0, 0);
        break;
    case 7:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL)
            Chara_SetHp(PL, *a);
        break;
    case 8:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL)
            Chara_SetMp(PL, *a);
        break;
    case 9:
        s->res2 = PL ? (s->res = Chara_GetHp(PL)) : (s->res = 0);
        s->pc += 1;
        break;
    case 10:
        s->res2 = PL ? (s->res = Chara_GetMp(PL)) : (s->res = 0);
        s->pc += 1;
        break;
    case 11:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) {
            PL->action = *a;
            PL->currentAction = ACTION_NONE;
            PL->flags |= 0x100000;
        }
        return 0;
    case 12:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) {
            PL->primaryAction = *a;
            PL->flags |= 2;
        }
        break;
    case 13:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) {
            PL->secondaryAction = *a;
            PL->flags |= 0x200;
        }
        break;
    case 14:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->leader) {
            r = PL->leader->options & *a;
            s->res = r;
            s->res2 = r;
        }
        break;
    case 15:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->partner) {
            r = PL->partner->options & *a;
            s->res = r;
            s->res2 = r;
        }
        break;
    case 16:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) {
            PL->serial = GameState_NextSerial();
            PL->f80 = *a;
        }
        break;
    case 17:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        if (PL)
            Actor_StartOverlay(PL, *c, *a, -1, *b);
        break;
    case 18: {
        if (PL)
            Actor_SetSpeedFixed(PL, Actor_GetFieldSpeed(PL));
        s->pc += 1;
        break;
    }
    case 19:
        s->res2 = PL ? (s->res = Item_GetScriptIndex(PL->usedItemCategory, PL->usedItemId)) : (s->res = 0);
        s->pc += 1;
        break;
    case 20:
        if (PL)
            Actor_Reappear(PL);
        s->pc += 1;
        break;
    case 21:
        if (PL) {
            PL->stateFlags |= 0x10000;
            Actor_StartFade(PL, 1, 0xFFFFFF, 0x10);
            PL->reappearDelay = 0x96;
        }
        s->pc += 1;
        break;
    case 22:
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->safeTime) {
            s->res = 1;
            s->res2 = 1;
        }
        s->pc += 1;
        break;
    case 23:
        s->res = 0;
        s->res2 = 0;
        if (PL) {
            r = EnemyId_GetRank(PL->charaId, PL->id);
            s->res = r;
            s->res2 = r;
        }
        s->pc += 1;
        break;
    case 24:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        if (PL && PL->partner)
            Actor_StartOverlay(PL->partner, *c, *a, -1, *b);
        break;
    case 25:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL)
            Actor_PlayActionSe(PL, *a);
        break;
    case 26:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        if (PL)
            Actor_StartTint(PL, *a, *b, *c, *d);
        break;
    case 27:
        if (PL)
            Player_UseItem(PL->usedItemCategory, PL->usedItemId);
        s->pc += 1;
        break;
    case 28:
        if (PL)
            Player_UseSkill(PL->usedSkill, PL->skillCost);
        s->pc += 1;
        break;
    case 29:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->leader) {
            r = PL->leader->stateFlags & *a;
            s->res = r;
            s->res2 = r;
        }
        break;
    case 50:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL) {
            Actor_PlayMotion(PL, *a, *b, 0.0f);
            PL->motionSet->flags |= 4;
        }
        break;
    case 51:
        if (!PL)
            return 0;
        if (!(PL->motionSet->flags & 2))
            return 0;
        s->pc += 1;
        break;
    case 52:
        s->res2 = PL ? (s->res = PL->motionSet->flags & 2) : (s->res = 0);
        s->pc += 1;
        break;
    case 53: {
        Actor *o;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL && (o = Actor_FindByLeader(PL)) != 0) {
            o->secondaryAction = *a;
            o->flags |= 0x200;
        }
        break;
    }
    case 54:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, (int **)&fb);
        s->res = 0;
        s->res2 = 0;
        if (PL) {
            switch (*a) {
            case 0: {
                float f = Actor_GetStickTurn(PL, 0) * 57.29578f;
                Actor *p = PL;
                Actor_TurnToDeg(p, f + Actor_GetYaw((Actor *)p) * 57.29578f, *fb);
                s->res = 1;
                s->res2 = 1;
            } break;
            case 1: {
                if (PL->nearestTarget) {
                    Vec3WA t;
                    Vec3WA *pt = &t;
                    Vec3WA p;
                    Vec3WA q;
                    Actor_GetPos(PL, &p);
                    Actor_GetPos(PL->nearestTarget, &q);
                    Sub(t, q, p);
                    p = t;
                    Normalize(t, p);
                    p = t;
                    float ang = sceVfpuScalarAtan2(p.x, p.z);
                    Actor_SetRotY(PL, ang);
                    s->res = 1;
                    s->res2 = 1;
                }
            } break;
            case 2: {
                if (PL->targetActor) {
                    Vec3WA q;
                    Actor_GetPos(PL->targetActor, &q);
                    Actor_TurnTowardPosition(PL, &q, *fb);
                    s->res = 1;
                    s->res2 = 1;
                }
            } break;
            case 3: {
                Actor *o = PL->leader;
                if (o && o->nearestTarget) {
                    Vec3WA t;
                    Vec3WA *pt = &t;
                    Vec3WA p;
                    Vec3WA q;
                    Actor_GetPos(PL, &p);
                    Actor_GetPos(o->nearestTarget, &q);
                    Sub(t, q, p);
                    p = t;
                    Normalize(t, p);
                    p = t;
                    float ang = sceVfpuScalarAtan2(p.x, p.z);
                    Actor_SetRotY(PL, ang);
                    s->res = 1;
                    s->res2 = 1;
                }
            } break;
            case 4: {
                if (PL->leader) {
                    Vec3WA t;
                    Vec3WA *pt = &t;
                    Vec3WA p;
                    Vec3WA q;
                    Actor_GetPos(PL, &p);
                    Actor_GetPos(PL->leader, &q);
                    Sub(t, q, p);
                    p = t;
                    Normalize(t, p);
                    p = t;
                    float ang = sceVfpuScalarAtan2(p.x, p.z);
                    Actor_SetRotY(PL, ang);
                    s->res = 1;
                    s->res2 = 1;
                }
            } break;
            case 5: {
                if (PL->partner) {
                    Vec3WA q;
                    Actor_GetPos(PL->partner, &q);
                    Actor_TurnTowardPosition(PL, &q, *fb);
                    s->res = 1;
                    s->res2 = 1;
                }
            } break;
            }
        }
        break;
    case 55:
        if (PL) {
            if (!Actor_IsMoveDone(PL))
                return 0;
        }
        s->pc += 1;
        break;
    case 56:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL)
            Actor_SetHands(PL, *a, *b, 0);
        break;
    case 57: {
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        float *pf = (float *)s->pc;
        if (PL) {
            Vec3WA o;
            Actor_ResolvePosition(PL, *a, &o, pf[0], pf[1], pf[2]);
            Actor_SetPosVec(PL, &o);
            pf = (float *)s->pc;
        }
        s->pc = (int *)(pf + 3);
        break;
    }
    case 58: {
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        float *pf = (float *)s->pc;
        if (PL) {
            float ang = Actor_ResolveTurnAngle(PL, *a, *pf * 0.017453292f);
            Actor_SetRotY(PL, ang);
            pf = (float *)s->pc;
        }
        s->pc = (int *)(pf + 1);
        break;
    }
    case 59:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL) {
            if (PL->motionMode == -1)
                Actor_PlayMotion(PL, *a, *b, 0.0f);
            else
                Actor_PlayMotion(PL, *a, PL->motionMode, 0.0f);
        }
        break;
    case 60:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        break;
    case 61:
        s->res2 = PL ? (s->res = PL->buttons[0]) : (s->res = 0);
        s->pc += 1;
        break;
    case 62:
        s->res2 = PL ? (s->res = PL->buttons[2]) : (s->res = 0);
        s->pc += 1;
        break;
    case 63:
        s->res2 = PL ? (s->res = PL->buttons[3]) : (s->res = 0);
        s->pc += 1;
        break;
    case 64:
        s->res2 = PL ? (s->res = PL->buttons[1]) : (s->res = 0);
        s->pc += 1;
        break;
    case 65:
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->leader) {
            r = PL->leader->buttons[0];
            s->res = r;
            s->res2 = r;
        }
        s->pc += 1;
        break;
    case 66:
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->leader) {
            r = PL->leader->buttons[2];
            s->res = r;
            s->res2 = r;
        }
        s->pc += 1;
        break;
    case 67:
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->leader) {
            r = PL->leader->buttons[3];
            s->res = r;
            s->res2 = r;
        }
        s->pc += 1;
        break;
    case 68:
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->leader)
            s->res2 = s->res = PL->leader->buttons[1];
        s->pc += 1;
        break;
    case 69:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        {
            Actor *p = PL;
            Model *q = &p->model;
            if (p) {
                float f = q->frame;
                Actor_PlayMotion(p, *a, *b, f);
            }
        }
        break;
    case 70:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL)
            Actor_ShowWeapon(PL, *a, *b);
        break;
    case 71: {
        if (PL)
            Actor_PlayMotion(PL, -1, SkillData_Get18(PL->usedSkill), 0.0f);
        s->pc += 1;
        break;
    }
    case 72:
        s->res2 = PL ? (s->res = PL->usedSkill) : (s->res = 0);
        s->pc += 1;
        break;
    case 73:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL)
            ActorMgr_RequestHidden(PL, *a, *b);
        break;
    case 74:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL)
            PL->firstLock = *a;
        break;
    case 75:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL)
            ActorMgr_RequestHidden(PL, *a, *b);
        break;
    case 76:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL)
            PL->secondLock = *a;
        break;
    case 77:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) {
            if (*a)
                PL->motionSet->flags |= 4;
            else
                PL->motionSet->flags &= ~4;
        }
        break;
    case 96:
        if (PL) {
            if (PL->partner) {
                Vec3WA pa;
                Vec3WA pb;
                Vec3WA pf;
                Vec3WA pe;
                Actor_GetPos(PL, &pa);
                GetNodeR(PL->partner, 3, pb, Arg(s, 1), 0.0f, 0.0f);
                pa.y += 0.5f;
                pb.y += 0.5f;
                r = CollisionGroup_RayCast(BgField_GetCollisionList(pa.y), &pa, &pb, 2, &pe, &pf, 0);
                s->res = r;
                s->res2 = r;
            } else {
                s->res = 0;
                s->res2 = 0;
            }
        }
        s->pc += 2;
        break;
    case 100:
        r = 0;
        if (PL) {
            r = s->res = Actor_StartAutoBattle(PL);
        }
        s->res2 = r;
        s->pc += 1;
        break;
    case 101:
        if (PL) {
            FieldObj *h = FieldObj_FindNearest(&PL->position, 0x1000, 0x10020, 0);
            if (h) {
                r = AreaShape_RemoveGroup((*(void **)&h->id), 1);
                s->res = r;
                s->res2 = r;
                if (r) {
                    PL->treasureCount++;
                    PL->aiEvents |= 8;
                }
            }
        }
        s->pc += 1;
        break;
    case 102:
        if (PL) {
            Actor_RunAiScript(PL, (int *)PL->floorScript, 0);
            Actor_TickCooldown(PL);
        }
        s->pc += 1;
        break;
    case 103:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL) {
            Actor *t;
            int k;
            int id;
            if (*a) {
                if (!PL->partner)
                    break;
                k = *b;
                t = PL->partner;
            } else {
                k = *b;
                t = PL;
            }
            id = 0;
            switch (k) {
            case 0:
                id = t->fieldEffectId;
                break;
            case 1:
                id = t->fieldEffectGroup;
                break;
            }
            if (id != -1) {
                Vec3WA v = t->position;
                v.y += 0.35f;
                DungeonDamage_Show(&v, id, -1, 0, *b);
            }
        }
        break;
    case 104: {
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->nearestTarget) {
            if (Actor_CompareLevel(PL, PL->nearestTarget) == 2) {
                s->res = 1;
                s->res2 = 1;
            }
        }
        s->pc += 1;
        break;
    }
    case 105: {
        int v = s->pc[1];
        if (PL)
            SetMotionPaused(PL, v != 0);
    }
        s->pc += 2;
        break;
    case 106:
        if (PL) {
            Actor *p = PL;
            if (p->fx == 0) {
                int id = -1;
                id = PickId(CharaId_GetBase(p->id));
                if (id != -1)
                    p->fx = FieldEffect_Attach(p, id, 0x385, 3, -1.0f);
            }
        }
        s->pc += 1;
        break;
    case 107:
        if (PL)
            PL->speedScale = PL->baseSpeedScale;
        s->pc += 1;
        break;
    case 108:
        if (PL)
            PL->speedScale = 1.0f;
        s->pc += 1;
        break;
    case 109:
        Chara_SetTaskEnabled(s->pc[1] != 0);
        s->pc += 2;
        break;
    }
    return s->pc;
}
