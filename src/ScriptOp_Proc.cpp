#include "game/script_context.h"
#include "game/vec_copy.h"
#include "game/vec.h"
#include "game/script.h"
struct S3F0 { char p[0x10C]; float frame; float Get() { return frame; } };
struct Pl {
    char pad0[0x14];
    int kind;
    char pad1[0x4];
    unsigned int flags;
    char pad2[0x8];
    int motionMode;
    int action;
    int currentAction;
    int primaryAction;
    int secondaryAction;
    unsigned int options;
    unsigned int stateFlags;
    char pad3[0x8];
    unsigned int aiEvents;
    char pad4[0x30];
    int f80;
    int serial;
    char pad5[0x50];
    int firstLock;
    int secondLock;
    int reappearDelay;
    int safeTime;
    char pad6[0x158];
    int buttons0;
    int buttons1;
    int buttons2;
    int buttons3;
    char pad7[0x194];
    int treasureCount;
    char pad8a[0x8];
    S3F0 resource;
    char pad8b[0xB0];
    unsigned char f5B0;
    char pad9[0x32B];
    unsigned int * motionSet;
    char pad10[0x4C];
    struct Pl * nearestTarget;
    struct Pl * leader;
    struct Pl * partner;
    char pad11[0x18];
    int floorScript;
    char pad12[0xCC];
    Vec3WA pos;
    char pad13[0x1144];
    int usedItemCategory;
    int usedItemId;
    int fieldEffectId;
    int fieldEffectGroup;
    int usedSkill;
    int skillCost;
    char pad14[0x4];
    int charaId;
    char pad15[0xC];
    struct Pl * targetActor;
    char pad16[0x1C];
    int fx;
    char pad17[0x14];
    float baseSpeedScale;
    float speedScale;
    void Set5B0(bool v) { f5B0 = v; }
};

struct Hit { char p[0xE8]; void *id; };
struct Sub35 { char p[0x1C]; unsigned int flags; char p20[0x18]; int secondaryAction; };
extern "C" ScriptContext g_ScriptContext;
extern "C" void Vfpu_Vec3Sub(Vec3Copy *, const Vec3WA *, const Vec3WA *);
extern "C" void Vfpu_Vec3Normalize(Vec3Copy *, const Vec3WA *);
inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec3Copy r; Vfpu_Vec3Sub(&r, &a, &b); o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Normalize(Vec3WA &o, const Vec3WA &v) { Vec3Copy r; Vfpu_Vec3Normalize(&r, &v); o.x = r.x; o.y = r.y; o.z = r.z; }
extern "C" void Chara_InitCommon(void);
extern "C" void Proc_UpdateInput(void);
extern "C" void Proc_UpdateAnimations(void);
extern "C" void Proc_UpdatePositions(void);
extern "C" void Proc_UpdateCollisions(void);
extern "C" void Proc_Render3D(void);
extern "C" void *Chara_LoadModel(void *, void *, int, int, int, int, void *, short, void *, int, int, void *, void *, void *, void *);
extern "C" void Chara_SetHp(Pl *p, int a);
extern "C" void Chara_SetMp(Pl *p, int a);
extern "C" int Chara_GetHp(Pl *p);
extern "C" int Chara_GetMp(Pl *p);
extern "C" int GameState_NextSerial(void);
extern "C" void Actor_StartOverlay(Pl *p, int a, int b, int c, int d);
extern "C" int Actor_GetFieldSpeed(Pl *p);
extern "C" void Actor_SetSpeedFixed(Pl *p, int a);
extern "C" int Item_GetScriptIndex(int a, int b);
extern "C" void Actor_Reappear(Pl *p);
extern "C" void Actor_StartFade(Pl *p, int a, int b, int c);
extern "C" int EnemyId_GetRank(int a, int b);
extern "C" void Actor_PlayActionSe(Pl *p, int a);
extern "C" void Actor_StartTint(Pl *p, int a, int b, int c, int d);
extern "C" void Player_UseItem(int a, int b);
extern "C" void Player_UseSkill(int a, int b);
extern "C" void Actor_PlayMotion(Pl *p, int a, int b, float f);
extern "C" Sub35 *Actor_FindByLeader(Pl *p);
extern "C" void Actor_GetPos(Pl *p, Vec3WA *o);
extern "C" float sceVfpuScalarAtan2(float a, float b);
extern "C" void Actor_SetRotY(Pl *p, float f);
extern "C" void Actor_TurnTowardPosition(Pl *p, Vec3WA *o, float f);
extern "C" float Actor_GetStickTurn(Pl *p, int a);
extern "C" float Actor_GetYaw(Pl *p);
extern "C" void Actor_TurnToDeg(Pl *p, float a, float b);
extern "C" int Actor_IsMoveDone(Pl *p);
extern "C" void Actor_SetHands(Pl *p, int a, int b, int c);
extern "C" void Actor_ResolvePosition(Pl *p, int a, Vec3WA *o, float x, float y, float z);
extern "C" void Actor_SetPosVec(Pl *p, Vec3WA *o);
extern "C" float Actor_ResolveTurnAngle(Pl *p, int a, float f);
extern "C" void Actor_ShowWeapon(Pl *p, int a, int b);
extern "C" short SkillData_Get18(int a);
extern "C" void ActorMgr_RequestHidden(Pl *p, int a, int b);
extern "C" void *BgField_GetCollisionList(float f);
extern "C" int CollisionGroup_RayCast(void *a, Vec3WA *b, Vec3WA *c, int d, Vec3WA *e, Vec3WA *f, int g);
extern "C" int Actor_StartAutoBattle(Pl *p);
extern "C" Hit *FieldObj_FindNearest(Vec3WA *p, int a, int b, int c);
extern "C" int AreaShape_RemoveGroup(void *a, int b);
extern "C" void Actor_RunAiScript(Pl *p, int a, int b);
extern "C" void Actor_TickCooldown(Pl *p);
extern "C" void DungeonDamage_Show(Vec3WA *p, int a, int b, int c, int d);
extern "C" int Actor_CompareLevel(Pl *p, Pl *q);
extern "C" int CharaId_GetBase(int a);
extern "C" int FieldEffect_Attach(Pl *p, int a, int b, int c, float f);
extern "C" void Chara_SetTaskEnabled(unsigned char a);
#define PL (((Pl *)g_ScriptContext.actor))
inline int PickId(int k) { int id = 0x11F4004; if (k == 0x61 || k == 0x70) id = 0x11F4005; return id; }
inline void GetNodeR(Pl *t, int k, Vec3WA &o, float a, float b, float c) { Actor_ResolvePosition(t, k, &o, a, b, c); }
inline float Arg(Script *s, int k) { return ((float *)s->pc)[k]; }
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
        if (PL) Chara_SetHp(PL, *a);
        break;
    case 8:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) Chara_SetMp(PL, *a);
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
            PL->currentAction = -1;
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
        if (PL) Actor_StartOverlay(PL, *c, *a, -1, *b);
        break;
    case 18: {
        if (PL) Actor_SetSpeedFixed(PL, Actor_GetFieldSpeed(PL));
        s->pc += 1;
        break;
    }
    case 19:
        s->res2 = PL ? (s->res = Item_GetScriptIndex(PL->usedItemCategory, PL->usedItemId)) : (s->res = 0);
        s->pc += 1;
        break;
    case 20:
        if (PL) Actor_Reappear(PL);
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
            r = EnemyId_GetRank(PL->charaId, PL->kind);
            s->res = r;
            s->res2 = r;
        }
        s->pc += 1;
        break;
    case 24:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        if (PL && PL->partner) Actor_StartOverlay(PL->partner, *c, *a, -1, *b);
        break;
    case 25:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) Actor_PlayActionSe(PL, *a);
        break;
    case 26:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        if (PL) Actor_StartTint(PL, *a, *b, *c, *d);
        break;
    case 27:
        if (PL) Player_UseItem(PL->usedItemCategory, PL->usedItemId);
        s->pc += 1;
        break;
    case 28:
        if (PL) Player_UseSkill(PL->usedSkill, PL->skillCost);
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
            *PL->motionSet |= 4;
        }
        break;
    case 51:
        if (!PL) return 0;
        if (!(*PL->motionSet & 2)) return 0;
        s->pc += 1;
        break;
    case 52:
        s->res2 = PL ? (s->res = *PL->motionSet & 2) : (s->res = 0);
        s->pc += 1;
        break;
    case 53: {
        Sub35 *o;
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
            case 0:
                {
                    float f = Actor_GetStickTurn(PL, 0) * 57.29578f;
                    Pl *p = PL;
                    Actor_TurnToDeg(p, f + Actor_GetYaw(p) * 57.29578f, *fb);
                    s->res = 1;
                    s->res2 = 1;
                }
                break;
            case 1:
                {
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
                }
                break;
            case 2:
                {
                    if (PL->targetActor) {
                        Vec3WA q;
                        Actor_GetPos(PL->targetActor, &q);
                        Actor_TurnTowardPosition(PL, &q, *fb);
                        s->res = 1;
                        s->res2 = 1;
                    }
                }
                break;
            case 3:
                {
                    Pl *o = PL->leader;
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
                }
                break;
            case 4:
                {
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
                }
                break;
            case 5:
                {
                    if (PL->partner) {
                        Vec3WA q;
                        Actor_GetPos(PL->partner, &q);
                        Actor_TurnTowardPosition(PL, &q, *fb);
                        s->res = 1;
                        s->res2 = 1;
                    }
                }
                break;
            }
        }
        break;
    case 55:
        if (PL) {
            if (!Actor_IsMoveDone(PL)) return 0;
        }
        s->pc += 1;
        break;
    case 56:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL) Actor_SetHands(PL, *a, *b, 0);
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
            if (PL->motionMode == -1) Actor_PlayMotion(PL, *a, *b, 0.0f);
            else Actor_PlayMotion(PL, *a, PL->motionMode, 0.0f);
        }
        break;
    case 60:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        break;
    case 61:
        s->res2 = PL ? (s->res = PL->buttons0) : (s->res = 0);
        s->pc += 1;
        break;
    case 62:
        s->res2 = PL ? (s->res = PL->buttons2) : (s->res = 0);
        s->pc += 1;
        break;
    case 63:
        s->res2 = PL ? (s->res = PL->buttons3) : (s->res = 0);
        s->pc += 1;
        break;
    case 64:
        s->res2 = PL ? (s->res = PL->buttons1) : (s->res = 0);
        s->pc += 1;
        break;
    case 65:
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->leader) {
            r = PL->leader->buttons0;
            s->res = r;
            s->res2 = r;
        }
        s->pc += 1;
        break;
    case 66:
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->leader) {
            r = PL->leader->buttons2;
            s->res = r;
            s->res2 = r;
        }
        s->pc += 1;
        break;
    case 67:
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->leader) {
            r = PL->leader->buttons3;
            s->res = r;
            s->res2 = r;
        }
        s->pc += 1;
        break;
    case 68:
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->leader) s->res2 = s->res = PL->leader->buttons1;
        s->pc += 1;
        break;
    case 69:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        { Pl *p = PL; S3F0 *q = &p->resource; if (p) { float f = q->frame; Actor_PlayMotion(p, *a, *b, f); } }
        break;
    case 70:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL) Actor_ShowWeapon(PL, *a, *b);
        break;
    case 71: {
        if (PL) Actor_PlayMotion(PL, -1, SkillData_Get18(PL->usedSkill), 0.0f);
        s->pc += 1;
        break;
    }
    case 72:
        s->res2 = PL ? (s->res = PL->usedSkill) : (s->res = 0);
        s->pc += 1;
        break;
    case 73:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL) ActorMgr_RequestHidden(PL, *a, *b);
        break;
    case 74:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) PL->firstLock = *a;
        break;
    case 75:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL) ActorMgr_RequestHidden(PL, *a, *b);
        break;
    case 76:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) PL->secondLock = *a;
        break;
    case 77:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) {
            if (*a) *PL->motionSet |= 4;
            else *PL->motionSet &= ~4;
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
            Hit *h = FieldObj_FindNearest(&PL->pos, 0x1000, 0x10020, 0);
            if (h) {
                r = AreaShape_RemoveGroup(h->id, 1);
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
            Actor_RunAiScript(PL, PL->floorScript, 0);
            Actor_TickCooldown(PL);
        }
        s->pc += 1;
        break;
    case 103:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL) {
            Pl *t;
            int k;
            int id;
            if (*a) {
                if (!PL->partner) break;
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
                Vec3WA v = t->pos;
                v.y += 0.35f;
                DungeonDamage_Show(&v, id, -1, 0, *b);
            }
        }
        break;
    case 104: {
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->nearestTarget) { if (Actor_CompareLevel(PL, PL->nearestTarget) == 2) { s->res = 1; s->res2 = 1; } }
        s->pc += 1;
        break;
    }
    case 105:
        { int v = s->pc[1]; if (PL) PL->Set5B0(v != 0); }
        s->pc += 2;
        break;
    case 106:
        if (PL) { Pl *p = PL; if (p->fx == 0) { int id = -1; id = PickId(CharaId_GetBase(p->kind)); if (id != -1) p->fx = FieldEffect_Attach(p, id, 0x385, 3, -1.0f); } }
        s->pc += 1;
        break;
    case 107:
        if (PL) PL->speedScale = PL->baseSpeedScale;
        s->pc += 1;
        break;
    case 108:
        if (PL) PL->speedScale = 1.0f;
        s->pc += 1;
        break;
    case 109:
        Chara_SetTaskEnabled(s->pc[1] != 0);
        s->pc += 2;
        break;
    }
    return s->pc;
}
