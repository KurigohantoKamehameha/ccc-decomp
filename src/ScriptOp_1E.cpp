#include "game/vec_copy.h"
#include "game/vec.h"
#include "game/script.h"
#include "game/effect.h"
#include "game/actor_funcs.h"

struct EffectView : Effect {
    void Set13(bool on) { flags = (flags & ~0x2000) | (on << 13); }
};

struct __attribute__((aligned(16))) Mat {
    union {
        float m[16];

        struct {
            Vec4A r0, r1, r2, r3;
        };
    };
};

struct __attribute__((aligned(16))) Mtx {
    char p[0x30];
    float x, y, z, w;
};

struct Pl {
    char p0[0x1E0];
    Mat matrix;
    char p220[0x3F0 - 0x220];
    char resource[0x10];
    char p400[0x92C - 0x400];
    Pl *nearestTarget;
    char p930[4];
    Pl *partner;
    char p938[0xA20 - 0x938];
    Vec3WA pos;
};

struct Obj {
    char p[0x170];
    float x, y, z;
    char p17C[0x190 - 0x17C];
    float rx, ry, rz;
};

struct Cam {
    char p0[0xC];
    Pl *player;
    char p10[8];
    Obj *obj;
    unsigned int flags;
    Vec3WA pos;
    Vec3WA rot;
    Mat mat;
    unsigned int effectOptions;
    int effectKey;
    int effectTime;
};

extern "C" Cam g_ScriptContext;
extern "C" unsigned int strlen(const char *s);
extern "C" void *memcpy(void *d, const void *s, unsigned int n);
extern "C" void Vfpu_Vec3Sub(Vec3Copy *, const Vec3WA *, const Vec3WA *);
extern "C" void Vfpu_Vec3Add(Vec3Copy *, const Vec3WA *, const Vec3WA *);
extern "C" void Vfpu_Vec3Normalize(Vec3Copy *, const Vec3WA *);
extern "C" void Vfpu_Vec3Scale(Vec3Copy *, const Vec3WA *, float);
extern "C" void Vfpu_Mat4Identity(Mat *);
extern "C" void Vfpu_Mat4Mul(Mat *, Mat *, Mat *);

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

inline void Scale3(Vec3WA &o, const Vec3WA &v, float f)
{
    Vec3Copy r;
    Vfpu_Vec3Scale(&r, &v, f);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline Vec3WA Scaled(const Vec3WA &v, float f)
{
    Vec3Copy r;
    Vfpu_Vec3Scale(&r, &v, f);
    Vec3WA o;
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
    return o;
}

inline void Add3(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3Copy r;
    const Vec3WA *pb = &b;
    Vfpu_Vec3Add(&r, &a, pb);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

extern "C" void EffectSystem_ResetEffects(void);
extern "C" void EffectSystem_SetPaused(unsigned char a);
extern "C" void FieldEffect_Add(void);
extern "C" EffectView *EffectSystem_CreateWithCallback(int id, int a, void (*cb)(void));
extern "C" void Effect_ApplySpawnParams(EffectView *t);
extern "C" int Effect_CreateWithRange(int a, int b, int *pc);
extern "C" void ScreenBreak_Start(int a);
extern "C" void FieldEffect_FollowActorAlways(void);
extern "C" void FieldEffect_FollowActor(void);
extern "C" void FieldEffect_FollowObj(void);
extern "C" void FieldEffect_UpdateTimeScale(void);
extern "C" void ScreenBreak_FadeOut(void);
extern "C" void Effect_Delete(void *a);
extern "C" void FieldEffect_DeleteById(int a);
extern "C" void FieldEffect_DeleteByKey2(int a);
extern "C" void FieldEffect_SetScaleById(int a, float f);
extern "C" void FieldEffect_SetScaleByKey2(int a, float f);
extern "C" void FieldEffect_SpawnWithAlpha(int a);
extern "C" EffectView *FieldEffect_Attach(Pl *p, int a, int b, int c, float f);
extern "C" void Model_GetWorldMatrixById(void *a, int b, Mtx *m);
extern "C" void *BgField_GetCollision(void);
extern "C" int CollisionData_RayCast(void *a, Vec3WA *b, Vec3WA *c, int d, int e, Vec3WA *f, int g, int h, int i);
extern "C" float sinf(float f);
extern "C" float cosf(float f);
extern "C" Obj *FieldObj_FindByName(int *pc, int a);
extern "C" EffectView *FieldEffect_FindById(int a);
extern "C" EffectView *FieldEffect_FindByKey2(int a);
extern "C" void Effect_RequestEnd(EffectView *m);
extern "C" void Effect_ClearTracksOf(EffectView *m);
extern "C" void FieldEffect_DeleteFirstByActor(int *name, int a);
#define C g_ScriptContext
#define F(k) (((float *)s->pc)[k])

inline void Scale(Mat *m, const Vec4A *v)
{
    Mat sm;
    Vfpu_Mat4Identity(&sm);
    sm.m[0] = v->x;
    sm.m[5] = v->y;
    sm.m[10] = v->z;
    Vfpu_Mat4Mul(m, m, &sm);
}

extern "C" int *ScriptOp_1E(Script *s)
{
    int *a;
    int *b;
    int *c;
    float *fb;
    int *pc = s->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 2:
        EffectSystem_ResetEffects();
        s->pc += 1;
        break;
    case 3:
        s->pc = Script_ReadOpOperand(s, pc, &a);
        EffectSystem_SetPaused(*a != 0);
        break;
    case 4: {
        EffectView *t;
        s->pc = Script_ReadOpOperands2(s, pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        t = EffectSystem_CreateWithCallback(*a << 24 | *b << 12 | *c, 1, FieldEffect_Add);
        if (t) {
            Effect_ApplySpawnParams(t);
        }
        s->res = (int)t;
        s->res2 = (int)t;
        break;
    }
    case 5: {
        int *p = Script_ReadOpOperand(s, pc, &a);
        int r;
        s->pc = p;
        r = Effect_CreateWithRange(*a, 0, p);
        s->res = r;
        s->res2 = r;
        s->pc += 2;
        break;
    }
    case 6:
        ScreenBreak_Start(0);
        s->pc += 1;
        break;
    case 7: {
        void *ac;
        int *p;
        int n;
        s->pc = Script_ReadOpOperand(s, pc, &a);
        s->res = 0;
        s->res2 = 0;
        ac = Actor_FindByName((const char *)s->pc);
        if (ac) {
            EffectView *t = EffectSystem_CreateWithCallback(*a, 1, FieldEffect_Add);
            if (t) {
                Effect_ApplySpawnParams(t);
                if (*a == 0x11F4000) {
                    t->updateCallback = (void *)FieldEffect_FollowActorAlways;
                    t->updateArg = ac;
                } else {
                    t->updateCallback = (void *)FieldEffect_FollowActor;
                    t->updateArg = ac;
                }
            }
            s->res = (int)t;
            s->res2 = (int)t;
        }
        pc = s->pc;
        n = strlen((const char *)pc) + 1;
        s->pc = pc + ((n + 3) & ~3) / 4;
        break;
    }
    case 8: {
        void *ac;
        s->pc = Script_ReadOpOperands2(s, pc, &a, &b);
        s->res = 0;
        s->res2 = 0;
        ac = 0;
        if (*b) {
            if (C.player)
                ac = C.player->partner;
        } else
            ac = C.player;
        if (ac) {
            EffectView *t = EffectSystem_CreateWithCallback(*a, 1, FieldEffect_Add);
            if (t) {
                Effect_ApplySpawnParams(t);
                if (*a == 0x11F4000) {
                    t->updateCallback = (void *)FieldEffect_FollowActorAlways;
                    t->updateArg = ac;
                } else {
                    t->updateCallback = (void *)FieldEffect_FollowActor;
                    t->updateArg = ac;
                }
            }
            s->res = (int)t;
            s->res2 = (int)t;
        }
        break;
    }
    case 9: {
        int *p = Script_ReadOpOperand(s, pc, &a);
        int r;
        s->pc = p;
        r = Effect_CreateWithRange(*a, 1, p);
        s->res = r;
        s->res2 = r;
        s->pc += 2;
        break;
    }
    case 10:
        ScreenBreak_FadeOut();
        s->pc += 1;
        break;
    case 11:
        s->pc = Script_ReadOpOperand(s, pc, &a);
        s->res = 0;
        s->res2 = 0;
        if (C.obj) {
            EffectView *t = EffectSystem_CreateWithCallback(*a, 1, FieldEffect_Add);
            if (t) {
                Obj *o;
                Effect_ApplySpawnParams(t);
                o = C.obj;
                t->updateCallback = (void *)FieldEffect_FollowObj;
                t->updateArg = o;
            }
            s->res = (int)t;
            s->res2 = (int)t;
        }
        break;
    case 12:
        s->pc = Script_ReadOpOperand(s, pc, &a);
        if ((void *)*a)
            Effect_Delete((void *)*a);
        break;
    case 13: {
        EffectView *t;
        s->pc = Script_ReadOpOperands2(s, pc, &a, &b);
        t = EffectSystem_CreateWithCallback(*a, 1, FieldEffect_Add);
        if (t) {
            Effect_ApplySpawnParams(t);
            int *x = b;
            t->updateCallback = (void *)FieldEffect_UpdateTimeScale;
            t->updateArg = x;
        }
        s->res = (int)t;
        s->res2 = (int)t;
        break;
    }
    case 14:
        s->pc = Script_ReadOpOperand(s, pc, &a);
        s->res = 0;
        s->res2 = 0;
        if (C.player) {
            EffectView *t = EffectSystem_CreateWithCallback(*a, 1, FieldEffect_Add);
            if (t) {
                Effect_ApplySpawnParams(t);
            }
            s->res = (int)t;
            s->res2 = (int)t;
        }
        break;
    case 15:
        s->pc = Script_ReadOpOperand(s, pc, &a);
        if (C.flags & 0x10) {
            FieldEffect_DeleteByKey2(*a);
            C.flags &= ~0x10;
        } else {
            FieldEffect_DeleteById(*a);
        }
        break;
    case 16:
        s->pc = Script_ReadOpOperands2(s, pc, &a, (int **)&fb);
        if (C.flags & 0x10) {
            FieldEffect_SetScaleByKey2(*a, *fb);
            C.flags &= ~0x10;
        } else {
            FieldEffect_SetScaleById(*a, *fb);
        }
        break;
    case 17:
        s->pc = Script_ReadOpOperand(s, pc, &a);
        FieldEffect_SpawnWithAlpha(*a);
        break;
    case 18: {
        int x = s->pc[1];
        int y = s->pc[2];
        int z = s->pc[3];
        s->res = 0;
        s->res2 = 0;
        if (C.player) {
            EffectView *t = FieldEffect_Attach(C.player, x, y, z, -1.0f);
            if (t) {
                Effect_ApplySpawnParams(t);
            }
            s->res = (int)t;
            s->res2 = (int)t;
        }
        s->pc += 4;
        break;
    }
    case 100:
        s->pc = Script_ReadOpOperands2(s, pc, &a, &b);
        C.flags &= ~3;
        switch (*a) {
        case 0:
            C.pos.x = F(0);
            C.pos.y = F(1);
            C.pos.z = F(2);
            C.flags |= 1;
            break;
        case 1:
            if (C.player) {
                Vec3WA q;
                Actor_GetPos((Actor *)C.player, &q);
                C.pos.x = q.x + F(0);
                C.pos.y = q.y + F(1);
                C.pos.z = q.z + F(2);
            } else {
                Vec3WA z;
                z.x = 0.0f;
                z.y = 0.0f;
                z.z = 0.0f;
                C.pos = z;
            }
            C.flags |= 1;
            break;
        case 2:
            if (C.obj) {
                C.pos.x = C.obj->x + F(0);
                C.pos.y = C.obj->y + F(1);
                C.pos.z = C.obj->z + F(2);
            } else {
                Vec3WA z;
                z.x = 0.0f;
                z.y = 0.0f;
                z.z = 0.0f;
                C.pos = z;
            }
            C.flags |= 1;
            break;
        case 3:
            if (C.player) {
                Mtx m;
                Model_GetWorldMatrixById(C.player->resource, *b, &m);
                C.pos.x = m.x;
                C.pos.y = m.y;
                C.pos.z = m.z;
            } else {
                Vec3WA z;
                z.x = 0.0f;
                z.y = 0.0f;
                z.z = 0.0f;
                C.pos = z;
            }
            C.flags |= 1;
            break;
        case 4:
            if (C.obj) {
                Vec3WA top;
                Vec3WA bot;
                Vec3WA out;
                C.pos.x = C.obj->x + F(0);
                C.pos.y = C.obj->y + F(1);
                C.pos.z = C.obj->z + F(2);
                top.x = C.pos.x;
                top.y = C.pos.y + 100.0f;
                top.z = C.pos.z;
                bot.x = C.pos.x;
                bot.y = C.pos.y - 100.0f;
                bot.z = C.pos.z;
                int hit = CollisionData_RayCast(BgField_GetCollision(), &top, &bot, 1, 1, &out, 0, 0, 0);
                if (hit)
                    C.pos.y = out.y;
            } else {
                Vec3WA z;
                z.x = 0.0f;
                z.y = 0.0f;
                z.z = 0.0f;
                C.pos = z;
            }
            C.flags |= 1;
            break;
        case 5:
            if (C.player) {
                Vec4A t;
                Vec4A sc;
                Vec4A *psc = &sc;
                Model_GetWorldMatrixById(C.player->resource, *b, (Mtx *)&C.mat);
                t = C.mat.r3;
                sc.x = 100.0f;
                sc.y = 100.0f;
                sc.z = 100.0f;
                sc.w = 100.0f;
                Scale(&C.mat, &sc);
                C.mat.r3 = t;
            } else {
                Vfpu_Mat4Identity(&C.mat);
            }
            C.flags |= 2;
            break;
        case 6:
            if (C.player->partner) {
                Vec3WA q;
                Actor_GetPos((Actor *)C.player->partner, &q);
                C.pos.x = q.x + F(0);
                C.pos.y = q.y + F(1);
                C.pos.z = q.z + F(2);
            } else {
                C.pos.x = 0.0f;
                C.pos.y = 0.0f;
                C.pos.z = 0.0f;
            }
            C.flags |= 1;
            break;
        case 7:
            if (C.player->partner) {
                Mtx m;
                Model_GetWorldMatrixById(C.player->partner->resource, *b, &m);
                C.pos.x = m.x;
                C.pos.y = m.y;
                C.pos.z = m.z;
            } else {
                Vec3WA z;
                z.x = 0.0f;
                z.y = 0.0f;
                z.z = 0.0f;
                C.pos = z;
            }
            C.flags |= 1;
            break;
        case 8:
            Vfpu_Mat4Identity(&C.mat);
            C.pos.x = F(0);
            C.pos.y = F(1);
            C.pos.z = F(2);
            C.flags |= 2;
            break;
        case 9:
            if (C.player) {
                Mtx m;
                Model_GetWorldMatrixById(C.player->resource, *b, &m);
                C.pos.x = m.x - C.player->pos.x;
                C.pos.y = m.y - C.player->pos.y;
                C.pos.z = m.z - C.player->pos.z;
                memcpy(&C.mat, &C.player->matrix, 0x40);
            } else {
                Vfpu_Mat4Identity(&C.mat);
                C.mat.m[12] = 0.0f;
                C.pos.x = 0.0f;
                C.mat.m[13] = 0.0f;
                C.pos.y = 0.0f;
                C.mat.m[14] = 0.0f;
                C.pos.z = 0.0f;
            }
            C.flags |= 2;
            break;
        case 10:
            if (C.player->partner) {
                Mtx m;
                Model_GetWorldMatrixById(C.player->partner->resource, *b, &m);
                C.pos.x = C.mat.m[12] = m.x - C.player->partner->pos.x;
                C.pos.y = C.mat.m[13] = m.y - C.player->partner->pos.y;
                C.pos.z = C.mat.m[14] = m.z - C.player->partner->pos.z;
                memcpy(&C.mat, &C.player->partner->matrix, 0x40);
            } else {
                Vfpu_Mat4Identity(&C.mat);
                C.mat.m[12] = 0.0f;
                C.pos.x = 0.0f;
                C.mat.m[13] = 0.0f;
                C.pos.y = 0.0f;
                C.mat.m[14] = 0.0f;
                C.pos.z = 0.0f;
            }
            C.flags |= 2;
            break;
        case 11:
            if (C.player && C.player->nearestTarget) {
                C.pos.x = C.player->nearestTarget->pos.x + F(0);
                C.pos.y = C.player->nearestTarget->pos.y + F(1);
                C.pos.z = C.player->nearestTarget->pos.z + F(2);
                C.flags |= 1;
            } else {
                C.pos.x = C.player->pos.x + F(0);
                C.pos.y = C.player->pos.y + F(1);
                C.pos.z = C.player->pos.z + F(2);
                C.flags |= 1;
            }
            break;
        case 12:
            if (C.player && C.player->nearestTarget) {
                Vec3WA p;
                Vec3WA t;
                Vec3WA sc;
                Vec3WA *pt = &t;
                Sub(t, C.player->nearestTarget->pos, C.player->pos);
                p = t;
                Normalize(t, p);
                p = t;
                {
                    Vec3WA *pos = &C.player->pos;
                    Scale3(sc, p, F(0));
                    Add3(t, *pos, sc);
                }
                C.pos = t;
                C.pos.y += F(1);
                C.flags |= 1;
                break;
            }
            {
                float ang = Actor_GetYaw((Actor *)C.player);
                float px = C.player->pos.x;
                C.pos.x = px + sinf(ang) * F(0);
                C.pos.y = C.player->pos.y + F(1);
                float pz = C.player->pos.z;
                float cs = cosf(ang);
                C.pos.z = pz + cs * F(0);
                C.flags |= 1;
            }
            break;
        }
        s->pc += 3;
        break;
    case 101:
        s->pc = Script_ReadOpOperands2(s, pc, &a, &b);
        switch (*a) {
        case 0:
            C.rot.x = F(0) * 0.017453292f;
            C.rot.y = F(1) * 0.017453292f;
            C.rot.z = F(2) * 0.017453292f;
            break;
        case 1:
            if (C.player) {
                float ang = Actor_GetYaw((Actor *)C.player);
                C.rot.x = F(0) * 0.017453292f;
                C.rot.y = F(1) * 0.017453292f + ang;
                C.rot.z = F(2) * 0.017453292f;
            } else {
                Vec3WA z;
                z.x = 0.0f;
                z.y = 0.0f;
                z.z = 0.0f;
                C.rot = z;
            }
            break;
        case 2:
            if (C.obj) {
                C.rot.x = C.obj->rx + F(0) * 57.29578f;
                C.rot.y = C.obj->ry + F(1) * 57.29578f;
                C.rot.z = C.obj->rz + F(2) * 57.29578f;
            } else {
                C.rot.x = 0.0f;
                C.rot.y = 0.0f;
                C.rot.z = 0.0f;
            }
            break;
        }
        s->pc += 3;
        break;
    case 102: {
        void *ac = Actor_FindByName((const char *)(s->pc + 1));
        int *p = s->pc;
        int n = strlen((const char *)(p + 1)) + 1;
        s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        if (ac) {
            C.flags &= ~3;
            C.pos.x = ((Pl *)ac)->pos.x + F(0);
            C.pos.y = ((Pl *)ac)->pos.y + F(1);
            C.pos.z = ((Pl *)ac)->pos.z + F(2);
            C.flags |= 1;
        }
        s->pc += 3;
        break;
    }
    case 103: {
        Obj *o;
        int *p;
        int n;
        s->pc = Script_ReadOpOperand(s, pc, &a);
        o = FieldObj_FindByName(s->pc, *a);
        pc = s->pc;
        n = strlen((const char *)pc) + 1;
        s->pc = pc + ((n + 3) & ~3) / 4;
        if (o) {
            C.flags &= ~3;
            C.pos.x = o->x + F(0);
            C.pos.y = o->y + F(1);
            C.pos.z = o->z + F(2);
            C.rot.x = o->rx;
            C.rot.y = o->ry;
            C.rot.z = o->rz;
            C.flags |= 1;
        }
        break;
    }
    case 104: {
        EffectView *m;
        int id = pc[2];
        if (C.flags & 0x10) {
            m = FieldEffect_FindByKey2(id);
            C.flags &= ~0x10;
        } else {
            m = FieldEffect_FindById(id);
        }
        if (m)
            Effect_RequestEnd(m);
        s->pc += 3;
        break;
    }
    case 105: {
        EffectView *m;
        int id = pc[2];
        if (C.flags & 0x10)
            m = FieldEffect_FindByKey2(id);
        else
            m = FieldEffect_FindById(id);
        if (m)
            return 0;
        C.flags &= ~0x10;
        s->pc += 3;
        break;
    }
    case 106:
        C.effectOptions |= s->pc[1];
        C.flags |= 4;
        s->pc += 2;
        break;
    case 107: {
        EffectView *m;
        int id = pc[2];
        if (C.flags & 0x10) {
            m = FieldEffect_FindByKey2(id);
            C.flags &= ~0x10;
        } else {
            m = FieldEffect_FindById(id);
        }
        if (m)
            m->Set13(true);
        s->pc += 3;
        break;
    }
    case 108: {
        EffectView *m;
        int id = pc[2];
        if (C.flags & 0x10) {
            m = FieldEffect_FindByKey2(id);
            C.flags &= ~0x10;
        } else {
            m = FieldEffect_FindById(id);
        }
        if (m)
            m->flags &= ~0x2000;
        s->pc += 3;
        break;
    }
    case 109: {
        int id = pc[1];
        if (C.flags & 0x10) {
            FieldEffect_DeleteByKey2(id);
            C.flags &= ~0x10;
        } else {
            FieldEffect_DeleteById(id);
        }
        s->pc += 2;
        break;
    }
    case 110: {
        EffectView *m;
        int id = pc[1];
        if (C.flags & 0x10) {
            m = FieldEffect_FindByKey2(id);
            C.flags &= ~0x10;
        } else {
            m = FieldEffect_FindById(id);
        }
        if (m)
            Effect_ClearTracksOf(m);
        s->pc += 2;
        break;
    }
    case 111: {
        int *name = pc + 1;
        int n = strlen(s->str + 4) + 1;
        s->pc = (int *)((char *)pc + ((((n + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        FieldEffect_DeleteFirstByActor(name, s->pc[0]);
        s->pc += 1;
        break;
    }
    case 112:
        C.flags |= 8;
        C.effectKey = s->pc[1];
        s->pc += 2;
        break;
    case 113:
        C.flags |= 0x10;
        s->pc += 1;
        break;
    case 114:
        C.flags |= 0x20;
        C.effectTime = (int)F(1);
        s->pc += 2;
        break;
    case 115:
        C.effectOptions |= 1;
        C.flags |= 4;
        s->pc += 1;
        break;
    }
    return s->pc;
}
