#include "game/model.h"
#include "game/actor_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/script_state.h"
#include "game/game_camera.h"
#include "game/vec.h"
#include "game/script.h"
#include "game/palette_anim_funcs.h"
#include "game/flag_funcs.h"
#include "game/field_asset_funcs.h"
#include "game/area_shape_funcs.h"
#include "game/model_funcs.h"
#include "game/field_model_funcs.h"
#include "game/vec3_funcs.h"
#include "game/design_data_funcs.h"
#include "game/box_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/script_funcs.h"
#include "game/script_strings.h"
#include "game/trail_task_funcs.h"
#include "game/mem_funcs.h"
#include "game/libc_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/treasure_funcs.h"
#include "game/script_op_funcs.h"
#include "game/motion_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/angle_funcs.h"
#include "game/camera_globals.h"
#include "game/field_obj_globals.h"
#include "game/script_context_globals.h"
#include "game/vec_copy.h"
#include "game/vec_ops.h"

using namespace vec_ops;

struct FO {
    char p0[0x4C];
    Model **vars;
    char p50[0x94];
    int scriptId;
    int id;
    unsigned int flags;
    unsigned int drawFlags;
    int markerId;
    char pF8[0x28];
    char name[0x20];
    char name2[0x20];
    char p160[0x10];
    Vec3WA pos;
    float scaleX;
    char p184[0xC];
    float rx, ry, rz;
    char p19C[4];
    int shape;
    char p1A4[4];

    union {
        int i1A8;
        float drawDistance;
    };

    union {
        int i1AC;
        float a1AC;
    };

    float alphaFrom;
    float alphaTo;
    Actor *actor;
    char p1BC[4];
    Vec3WA tgt;
    int fadeFrame;
    int fadeFrames;
    char p1D8[4];
    int collisionData;
    int collision;
    char p1E4[0x10];
    int originalColor;
};

struct Task {
    char p[0x108];
    Vec3 pos;
    Vec3 rot;
};

struct Ent {
    short used;
    short id;
    char p[0x10];
};

struct Cam {
    char p0[0xC];
    FO *player;
    char p10[8];
    FO *obj;
    unsigned int flags;
    Vec3WA pos;
    Vec3WA rot;
};

extern "C" int FieldObj_FindScriptEntry(int, const char *, int *, int *);
extern "C" FO *FieldObj_New(int, int, int, Vec3WA *, Vec3WA *, Vec3WA *, int, int);
extern "C" void FieldObj_IsBarrier(FO *);
extern "C" void FieldObj_SetFlagsByName(int *, int);
extern "C" void FieldObj_ClearFlagsByName(int *, int);
extern "C" void FieldObj_UpdateAll(void);
extern "C" void FieldObj_UpdateManual(void);
extern "C" void FieldObj_SetRadiusByName(int *, float);
extern "C" void FieldObj_SetTakenFlag(FO *);
extern "C" void FieldObj_SetDoor(int, int);
extern "C" void FieldObj_SetSwitch(int, int);
extern "C" int FieldObj_IsRareTreasure(FO *);
extern "C" void FieldObj_SetDisabled(int *, int, int);
extern "C" void FieldObj_UpdateSinking(FO *);
extern "C" FO *FieldObj_FindByName(int *, int);
extern "C" void FieldObj_SetHidden(int *, int, int);
extern "C" void FieldObj_ToggleChocolate(int, int);
extern "C" void FieldObj_ToggleShieldLv1(int, int);
extern "C" void FieldObj_ToggleShieldLv2(int, int);
extern "C" void FieldObj_ToggleShieldLv3(int, int);
extern "C" void FieldObj_ToggleRaniDoor(int, int);
extern "C" void FieldObj_ToggleJinakoDoor(int, int);
extern "C" void FieldObj_SetHiddenById(int, int);
extern "C" void FieldObj_SetCheckpointActive(int, int);
extern "C" void FieldObj_ToggleShield(int, int);
extern "C" void FieldObj_UpdateFade(FO *);
extern "C" void FieldObj_RestoreColorAll(void);
extern "C" void FieldObj_DarkenAll(void);
extern "C" void FieldObj_AttachToActor(int *, int, int, int);
extern "C" void FieldObj_DetachFromActor(int *, int);
extern "C" void FieldObj_MoveByName(int *, int, Pos3W, int);
extern "C" void FieldObj_SetPosByName(int *, int, Pos3W);
extern "C" FO *FieldObj_FindById(int);

inline Vec4A Dir(const Vec4A &v)
{
    Vec4A r;
    Vfpu_Vec4Normalize3(&r, &v);
    r.w = 0.0f;
    return r;
}

inline Vec4A Scaled(const Vec4A &v, float f)
{
    Vec4A r;
    Vfpu_Vec4Scale(&r, &v, f);
    return r;
}

inline void SetPos(Model *r, const Vec3WA *p)
{
    if (p) {
        r->position.x = p->x;
        r->position.y = p->y;
        r->position.z = p->z;
    }
}

inline void SetRot(Model *r, const float *v)
{
    r->rotation.x = v[0];
    r->rotation.y = v[1];
    r->rotation.z = v[2];
}

inline void SetAlpha(Model *r, float a)
{
    r->flags |= 0x40;
    r->alpha = (int)(a * 255.0f);
}

inline void SetHide(Model *r, bool v)
{
    r->motionPaused = v;
}

struct Deletable {
    char p[0x44];
    virtual ~Deletable();
};

#define G ((Cam *)&g_ScriptContext)->obj
#define F(k) (((float *)script->pc)[k])

int *ScriptOp_FieldObj(Script *script)
{
    int *a;
    int *b;
    int *c;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
    case 1:
        break;
    case 2: {
        Vec3WA pos;
        Vec3WA sc;
        Vec3WA rot;
        int au0;
        int au1;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        float *p = (float *)script->pc;
        sc.x = 1.0f;
        sc.y = 1.0f;
        sc.z = 1.0f;
        pos.x = p[0];
        pos.y = p[1];
        pos.z = p[2];
        rot.x = p[3] * 0.017453292f;
        rot.y = p[4] * 0.017453292f;
        rot.z = p[5] * 0.017453292f;
        FO *o = 0;
        Vec3WA *ps = &sc;
        if (FieldObj_FindScriptEntry(-1, (const char *)(p + 6), &au0, &au1)) {
            o = FieldObj_New((int)(g_FieldObjLists[*a]), au0, au1, &pos, ps, &rot, 0, 0);
            strcpy(o->name, (char *)script->pc + 0x18);
        } else if (BgField_GetDesign()) {
            int i;
            int n = DesignData_GetModelCount((DesignData *)BgField_GetDesign());
            for (i = 0; i < n; i++) {
                if (strstr((const char *)DesignData_GetModel((DesignData *)BgField_GetDesign(), i),
                        (char *)script->pc + 0x18))
                    break;
            }
            if (i != n) {
                void **l = (void **)BgField_GetMap();
                if (l && *l) {
                    o = FieldObj_New((int)(g_FieldObjLists[*a]), 0, 0, &pos, ps, &rot, 0,
                        FieldModel_AcquireInstance((int *)(((void **)*l)[i])));
                    BgField_LoadCurrentFld((int)o, i);
                    strcpy(o->name, (char *)script->pc + 0x18);
                    FieldObj_IsBarrier(o);
                }
            }
        }
        if (o)
            o->markerId = *b;
        script->res2 = script->res = (int)o;
        int n;
        script->pc =
            (int *)((char *)script->pc +
                    (((((n = strlen((char *)script->pc + 0x18) + 1) + 3) & ~3) / 4) * sizeof(int) + 6 * sizeof(int)));
        break;
    }
    case 4: {
        float *fa;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, (int **)&fa);
        FO *o = (FO *)*a;
        if (o)
            o->drawDistance = *fa;
        break;
    }
    case 5: {
        Vec3WA pos;
        Vec3WA sc;
        Vec3WA rot;
        int u0;
        int u1;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        float *p = (float *)script->pc;
        sc.x = 1.0f;
        sc.y = 1.0f;
        sc.z = 1.0f;
        FO *o = 0;
        pos.x = p[0];
        pos.y = p[1];
        pos.z = p[2];
        Vec3WA *ps = &sc;
        rot.x = p[3] * 0.017453292f;
        rot.y = p[4] * 0.017453292f;
        rot.z = p[5] * 0.017453292f;
        u1 = 0;
        u0 = 0;
        void *e = (void *)FieldAsset_GetProp(*b);
        if (e) {
            FieldObj_FindScriptEntry(-1, (const char *)e + 4, &u0, &u1);
            FO *f = FieldObj_New(
                (int)(g_FieldObjLists[*a]), u0, u1, &pos, ps, &rot, 0, FieldModel_AcquireInstance((int *)e));
            if (f)
                strcpy(f->name, (const char *)e + 4);
            o = f;
        }
        script->res2 = script->res = (int)o;
        script->pc += 6;
        break;
    }
    case 6: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FO *o = (FO *)*a;
        if (o)
            o->flags |= *b;
        break;
    }
    case 7:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        FieldObj_SetFlagsByName(script->pc, *a);
        SkipString(script);
        break;
    case 8:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        FieldObj_ClearFlagsByName(script->pc, *a);
        SkipString(script);
        break;
    case 9: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FO *o = (FO *)*a;
        if (o)
            o->id = *b;
        break;
    }
    case 10: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        int r = (int)FieldModel_New((char *)script->pc, *a, (short)*b, 0, 1.0f);
        script->res2 = script->res = r;
        SkipString(script);
        break;
    }
    case 11:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        FieldModel_Delete((FieldModel *)(((FO **)g_FieldObjScripts[G->scriptId].vars)[*a]));
        break;
    case 12: {
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        int r = FieldModel_AcquireInstance((int *)(((FO **)g_FieldObjScripts[G->scriptId].vars)[*a]));
        script->res = r;
        script->res2 = r;
        break;
    }
    case 13:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldModel_ReleaseInstance(((FO **)g_FieldObjScripts[G->scriptId].vars)[*a], (void *)*b);
        break;
    case 14: {
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Model *r = (Model *)*a;
        SetPos(r, &G->pos);
        SetRot(r, &G->rx);
        Model_SetScale(r, G->scaleX * 0.1f);
        SetAlpha(r, G->a1AC);
        if (G->vars)
            *G->vars = r;
        G->originalColor = r->color;
        break;
    }
    case 15: {
        Vec3WA cp;
        Vec3 v0;
        Vec3 av1;
        Vec4A tt;
        Mat4A m;
        float d;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        void *ac = Actor_FindByKind(g_Camera->actorKind);
        Model *r = (Model *)*a;
        if (ac) {
            Actor_GetPos((Actor *)ac, &cp);
        } else {
            Vec3WA q;
            Vec3WA *pq = &q;
            q.x = g_Camera->target.x;
            q.y = g_Camera->target.y;
            q.z = g_Camera->target.z;
            cp = q;
        }
        if (r) {
            Model_GetBoneWorldMatrix(r, 0, &m);
            tt.x = m.m[12];
            tt.y = m.m[13];
            tt.z = m.m[14];
            tt.w = 1.0f;
            Model_GetBounds(r, (Vec4 *)&v0, (Vec4 *)&av1);
            Vfpu_Mat4Identity(&m);
            Vfpu_Mat4Translate(&m, &m, &tt);
            d = Box_GetDistance((Vec4 *)&cp, (Vec4 *)&v0, (Vec4 *)&av1, &m);
        } else {
            Vec3WA st;
            Sub(st, G->pos, cp);
            cp = st;
            d = Vfpu_Sqrtf(cp.x * cp.x + cp.y * cp.y + cp.z * cp.z);
        }
        script->res2 = script->res = 1;
        float f = (G->drawDistance - d) / 5.0f;
        if (f > 1.0f)
            f = 1.0f;
        else if (f <= 0.0f) {
            script->res = 0;
            f = 0.0f;
            script->res2 = 0;
        }
        if (r) {
            SetAlpha(r, f);
        }
        G->a1AC = f;
        break;
    }
    case 16: {
        int off = script->pc[1];
        G->shape = (int)(script->base + off);
        script->pc += 2;
        break;
    }
    case 18: {
        Mat4A m;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Model *r = (Model *)*a;
        Model_UpdateAnims(r);
        Model_UpdateTweens(r);
        if (G->flags & 0x2000) {
            Mat4A *dst = ((Mat4A *)&r->matrix);
            Mat4A *cam = (Mat4A *)GameCamera_GetInverseRotation(g_Camera);
            Model_BuildMatrix(r);
            Vfpu_Mat4Mul(dst, dst, cam);
        } else if (G->flags & 0x4000) {
            Mat4A *dst = ((Mat4A *)&r->matrix);
            Vfpu_Mat4Identity(&m);
            sceVfpuMatrix4RotY(&m, &m, -GameCamera_GetYaw(g_Camera));
            Model_BuildMatrix(r);
            Vfpu_Mat4Mul(dst, dst, &m);
        }
        break;
    }
    case 19:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Model_BuildMatrix((Model *)*a);
        break;
    case 20: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        Task *t = (Task *)EffectSystem_Create(*a << 24 | *b << 12 | *c, 1);
        if (t) {
            Vec3 v;
            v.x = G->pos.x + F(0);
            v.y = G->pos.y + F(1);
            v.z = G->pos.z + F(2);
            t->pos = v;
        }
        script->res2 = script->res = (int)t;
        script->pc += 3;
        break;
    }
    case 21: {
        script->res2 = script->res = 0;
        void *e = AreaShape_FindByFieldObj((FieldObj *)G);
        if (e) {
            Ent *t = (Ent *)Treasure_GetTable();
            if (t) {
                Ent *x = t + (*(int *)(*(int *)((char *)e + 4) + 0x28) >> 16);
                if (x->used) {
                    int r = Flag_GetRareTreasure(x->id);
                    script->res = r;
                    script->res2 = r;
                }
            }
        }
        script->pc += 1;
        break;
    }
    case 22: {
        Vec3WA st;
        Vec4A dir;
        float *fa;
        float *aafb;
        float *fc;
        Vec3WA tmp;
        Vec4A q;
        float yaw;
        Mat4A m;
        float apitch;
        float lim;
        float diff;
        script->pc = Script_ReadOpOperands2(script, script->pc, (int **)&fa, (int **)&aafb);
        script->pc = Script_ReadOperand(script, script->pc, (int **)&fc);
        q.x = 0.0f;
        q.y = 0.0f;
        q.z = 1.0f;
        q.w = 1.0f;
        Vec4A *pq;
        pq = &q;
        tmp = G->tgt;
        Sub(st, tmp, G->pos);
        tmp = st;
        yaw = sceVfpuScalarAtan2(tmp.x, tmp.z);
        apitch = Vec3_GetPitch((Vec3 *)&tmp);
        diff = Angle_AbsDiffRad(yaw, G->ry);
        lim = *aafb * 0.017453292f;
        if (lim < diff) {
            yaw = G->ry + lim;
        }
        if (diff < -0.017453292f * *aafb) {
            yaw = G->ry - lim;
        }
        diff = Angle_AbsDiffRad(apitch, G->rx);
        lim = *fc * 0.017453292f;
        if (lim < diff) {
            apitch = G->rx + lim;
        }
        if (diff < *fc * -0.017453292f)
            apitch = G->rx - lim;
        Vfpu_Mat4Identity(&m);
        sceVfpuMatrix4RotX(&m, &m, apitch);
        sceVfpuMatrix4RotY(&m, &m, yaw);
        Vfpu_Mat4TransformVec4(pq, &m, pq);
        G->rx = apitch;
        G->ry = yaw;
        q = Scaled(dir = Dir(q), *fa);
        G->pos.x = G->pos.x + q.x;
        G->pos.y = G->pos.y + q.y;
        G->pos.z = G->pos.z + q.z;
        break;
    }
    case 23: {
        Vec3WA pos;
        Vec3WA sc;
        Vec3WA rot;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (((Cam *)&g_ScriptContext)->player) {
            sc.x = 1.0f;
            sc.y = 1.0f;
            sc.z = 1.0f;
            Vec3WA *ps = &sc;
            pos.x = ((Cam *)&g_ScriptContext)->pos.x;
            pos.y = ((Cam *)&g_ScriptContext)->pos.y;
            pos.z = ((Cam *)&g_ScriptContext)->pos.z;
            rot.x = ((Cam *)&g_ScriptContext)->rot.x;
            rot.y = ((Cam *)&g_ScriptContext)->rot.y;
            rot.z = ((Cam *)&g_ScriptContext)->rot.z;
            FO *f = FieldObj_New((int)(g_FieldObjLists[*(int *)((char *)((Cam *)&g_ScriptContext)->player + 0x18)]),
                *(int *)((char *)((Cam *)&g_ScriptContext)->player + 0x10) + 10, *a, &pos, ps, &rot, 0, 0);
            if (f) {
                f->actor = (Actor *)((Cam *)&g_ScriptContext)->player;
                f->flags |= 0x20000000;
            }
            script->res2 = script->res = (int)f;
        } else {
            script->res2 = script->res = 0;
        }
        break;
    }
    case 24: {
        float *fa;
        float *fb;
        script->pc = Script_ReadOpOperands2(script, script->pc, (int **)&fa, (int **)&fb);
        script->pc = Script_ReadOperand(script, script->pc, &a);
        switch (*a) {
        case 1: {
            Actor_GetPos(G->actor, &G->tgt);
            G->tgt.y += *fb;
            break;
        }
        case 0: {
            if (G->actor->nearestTarget) {
                Actor_GetPos((Actor *)G->actor->nearestTarget, &G->tgt);
                G->tgt.y += *fb;
            } else {
                float ang = Actor_GetYaw(G->actor);
                G->tgt.x = G->pos.x + sinf(ang) * *fa;
                G->tgt.y = G->pos.y + *fb;
                G->tgt.z = G->pos.z + cosf(ang) * *fa;
            }
            break;
        }
        case 2:
            G->tgt.x = G->pos.x + sinf(G->ry) * *fa;
            G->tgt.y = G->pos.y + *fb;
            G->tgt.z = G->pos.z + cosf(G->ry) * *fa;
            break;
        case 3: {
            Actor *ac = 0;
            if (G->flags & 0x400)
                ac = (Actor *)Actor_FindByKind(0);
            else if (G->flags & 0x800)
                ac = (Actor *)Actor_FindByKind(2);
            if (ac) {
                G->tgt = ac->position;
                G->tgt.x = G->tgt.x + *fa;
                G->tgt.y = G->tgt.y + *fb;
            } else {
                G->tgt.x = 0.0f;
                G->tgt.y = 0.0f;
                G->tgt.z = 0.0f;
            }
            break;
        }
        }
        break;
    }
    case 25: {
        float *fc;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, (int **)&fc);
        void *r = 0;
        void *m = Mem_New(0x280);
        if (m) {
            TrailTask_Ctor(m, &G->pos, *a, *b, *fc);
            r = m;
        }
        script->res2 = script->res = (int)r;
        break;
    }
    case 26: {
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Deletable *o = (Deletable *)*a;
        delete o;
        break;
    }
    case 27: {
        Vec3WA d0;
        Vec3WA d1;
        float *fa;
        float d;
        script->pc = Script_ReadOpOperand(script, script->pc, (int **)&fa);
        Sub(d0, G->tgt, G->pos);
        d1 = d0;
        d = Vfpu_Sqrtf(d1.x * d1.x + d1.y * d1.y + d1.z * d1.z);
        script->res2 = (d <= *fa) ? (script->res = 1) : (script->res = 0);
        break;
    }
    case 28: {
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        int r = (int)FieldModel_NewInstance((int **)(void *)FieldAsset_GetModel(*a));
        script->res2 = script->res = r;
        break;
    }
    case 29: {
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        void *e = (void *)FieldAsset_GetModel(*a);
        int *p = script->pc;
        FieldModel_SetPaletteAnim((FieldModel *)e, p[0], p[1], p[2], p[3], p[4], ((float *)p)[5]);
        script->pc += 6;
        break;
    }
    case 30:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (*a)
            PaletteAnim_Update((PaletteAnim *)((char *)*a + 0x70));
        break;
    case 31:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (*a)
            PaletteAnim_Apply((PaletteAnim *)((char *)*a + 0x70));
        break;
    case 32:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        if (*a) {
            PaletteAnim_Restore((PaletteAnim *)((char *)*a + 0x70));
        }
        break;
    case 33:
        FieldObj_UpdateAll();
        FieldObj_UpdateManual();
        script->pc += 1;
        break;
    case 34: {
        float *f;
        script->pc = Script_ReadOpOperand(script, script->pc, (int **)&f);
        FieldObj_SetRadiusByName(script->pc, *f);
        SkipString(script);
        break;
    }
    case 35:
        ScriptOp_FieldObjStub(G);
        script->pc += 1;
        break;
    case 36:
        FieldObj_SetTakenFlag(G);
        script->pc += 1;
        break;
    case 37: {
        Mat4A m;
        Vec4A t;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Vfpu_Mat4Identity(&m);
        sceVfpuMatrix4RotY(&m, &m, G->ry);
        t.x = G->pos.x;
        t.y = G->pos.y;
        t.z = G->pos.z;
        t.w = 1.0f;
        Vfpu_Mat4Translate(&m, &m, &t);
        BgField_GetCollisionList();
        G->collisionData = FieldAsset_GetCollision(*a);
        G->collision = FieldAsset_AddCollision(G->collisionData, 0, &m);
        script->res2 = script->res = G->collision;
        break;
    }
    case 38:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldObj_SetDoor(*a, *b);
        break;
    case 39:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        switch (*a) {
        case 0:
            G->pos.x = G->pos.x + F(0);
            G->pos.y = G->pos.y + F(1);
            G->pos.z = G->pos.z + F(2);
            break;
        case 1:
        case 2:
            G->pos.x = G->pos.x + sinf(G->ry) * F(0);
            G->pos.z = G->pos.z + cosf(G->ry) * F(0);
            break;
        }
        script->pc += 3;
        break;
    case 40:
        G->a1AC = G->a1AC - ((float *)script->pc)[1];
        if (G->a1AC > 0.0f)
            return 0;
        G->a1AC = 0.0f;
        script->pc += 2;
        break;
    case 41:
        G->a1AC = G->a1AC + ((float *)script->pc)[1];
        if (G->a1AC < 0.0f)
            G->a1AC = 0.0f;
        else if (G->a1AC > 1.0f)
            G->a1AC = 1.0f;
        script->pc += 2;
        break;
    case 42: {
        void *ac;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        int o = *a;
        if (G->flags & 0x400)
            ac = Actor_FindByKind(0);
        else
            ac = Actor_FindByKind(2);
        G->pos = ((Actor *)ac)->position;
        SetPos((Model *)o, &G->pos);
        break;
    }
    case 43:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldObj_SetSwitch(*a, *b);
        break;
    case 44: {
        script->res2 = script->res = 0;
        void *e = AreaShape_FindByFieldObj((FieldObj *)G);
        int rare = FieldObj_IsRareTreasure(G);
        if (e) {
            Ent *t = (Ent *)Treasure_GetTable();
            if (t) {
                Ent *x = t + (*(int *)(*(int *)((char *)e + 4) + 0x28) >> 16);
                if (x->used == 0) {
                    if (rare)
                        script->res2 = script->res = Flag_GetRareTreasure(x->id);
                    else
                        script->res2 = script->res = Flag_GetTreasure(x->id);
                }
            }
        }
        script->pc += 1;
        break;
    }
    case 45: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldObj_SetDisabled(script->pc, *a, *b);
        void *bg = (void *)BgField_Get();
        if (bg != 0)
            BgField_UpdatePartCollisions((int)bg);
        SkipString(script);
        break;
    }
    case 46:
        FieldObj_UpdateSinking(G);
        script->pc += 1;
        break;
    case 47: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FO *f = FieldObj_FindByName(script->pc, *a);
        script->res2 = script->res = 0;
        if (f && (f->flags & *b)) {
            script->res = 1;
            script->res2 = 1;
        }
        int n;
        script->pc =
            (int *)((char *)script->pc + (((((n = strlen((const char *)script->pc) + 1) + 3) & ~3) / 4) * sizeof(int)));
        break;
    }
    case 48:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldObj_SetHidden(script->pc, *a, *b);
        SkipString(script);
        break;
    case 49:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldObj_ToggleChocolate(*a, *b);
        break;
    case 50:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldObj_ToggleShieldLv1(*a, *b);
        break;
    case 51:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldObj_ToggleShieldLv2(*a, *b);
        break;
    case 52:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldObj_ToggleShieldLv3(*a, *b);
        break;
    case 53: {
        Model *r = 0;
        if (script->pc[1] > 1 && script->pc[1] == 3)
            r = ((Model **)script->owner->vars)[script->pc[2]];
        if (r) {
            float d = 0.0f;
            if (script->pc[3] < 2 && script->pc[3] >= 0)
                d = ((float *)script->pc)[4];
            Model_UpdateAnims(r);
            Model_UpdateTweens(r);
            G->a1AC = G->a1AC - d;
            if (G->a1AC > 0.0f) {
                SetAlpha(r, G->a1AC);
                return 0;
            }
            G->a1AC = 0.0f;
            SetAlpha(r, G->a1AC);
            script->pc += 5;
        }
        break;
    }
    case 54: {
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        void *e = (void *)FieldAsset_GetModel(*a);
        script->res2 = e ? (script->res = 1) : (script->res = 0);
        break;
    }
    case 55: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        ((FO **)g_FieldObjScripts[G->scriptId].vars)[*a] = (FO *)*b;
        int v = *b;
        script->res = v;
        script->res2 = v;
        break;
    }
    case 56:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldObj_ToggleRaniDoor(*a, *b);
        break;
    case 57:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldObj_ToggleJinakoDoor(*a, *b);
        break;
    case 58:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        FieldObj_SetHiddenById(*a, *b);
        break;
    case 59: {
        int id = script->pc[2];
        FO *g = G;
        if (g) {
            Task *t = (Task *)EffectSystem_CreateWithCallback(id, 1, (unsigned char *)((void (*)())FieldEffect_Add));
            if (t) {
                Vec3 p;
                Vec3 r;
                p.x = g->pos.x;
                p.y = g->pos.y;
                p.z = g->pos.z;
                r.x = g->rx;
                r.y = g->ry;
                r.z = g->rz;
                t->pos = p;
                t->rot = r;
            }
        }
        script->pc += 3;
        break;
    }
    case 60:
        FieldObj_SetCheckpointActive(-1, script->pc[2]);
        script->pc += 3;
        break;
    case 61: {
        int id = script->pc[1];
        int on = script->pc[2];
        script->pc = script->pc + 3;
        FO *f = FieldObj_FindByName(script->pc, id);
        if (f && f->vars) {
            Model *r = *f->vars;
            if (r) {
                if (on)
                    SetHide(r, false);
                else
                    SetHide(r, true);
            }
        }
        SkipString(script);
        break;
    }
    case 62: {
        int id = script->pc[1];
        float v = ((float *)script->pc)[2];
        script->pc = script->pc + 3;
        FO *f = FieldObj_FindByName(script->pc, id);
        if (f && f->vars) {
            Model *r = *f->vars;
            if (r) {
                if (!(v < Motion_GetLength((Motion *)r->motion)))
                    v = Motion_GetLength((Motion *)r->motion);
                r->frame = v;
                SetHide(r, false);
                Model_UpdateAnims(r);
                SetHide(r, true);
            }
        }
        SkipString(script);
        break;
    }
    case 63: {
        int id = script->pc[1];
        int on = script->pc[2];
        FO *f = FieldObj_FindByName(script->pc + 3, id);
        if (f) {
            if (on)
                f->drawFlags &= ~1;
            else
                f->drawFlags |= 1;
        }
        script->pc += 3;
        int n;
        script->pc =
            (int *)((char *)script->pc + (((((n = strlen((char *)script->pc) + 1) + 3) & ~3) / 4) * sizeof(int)));
        break;
    }
    case 64:
        FieldObj_ToggleShield(script->pc[1], script->pc[2]);
        script->pc += 3;
        break;
    case 65: {
        int id = script->pc[1];
        int n1 = script->pc[2];
        float v1 = ((float *)script->pc)[3];
        float v2 = ((float *)script->pc)[4];
        int *name = script->pc + 5;
        FO *f = FieldObj_FindByName(name, id);
        if (f) {
            f->fadeFrame = 0;
            f->fadeFrames = n1;
            f->a1AC = v1;
            f->alphaFrom = v1;
            f->alphaTo = v2;
            if (f->drawFlags & 4)
                f->drawFlags &= ~4;
            if (v2 == 0.0f)
                f->drawFlags |= 8;
            else
                f->drawFlags &= ~8;
        }
        script->pc += 5;
        int n;
        script->pc =
            (int *)((char *)script->pc + (((((n = strlen((const char *)name) + 1) + 3) & ~3) / 4) * sizeof(int)));
        break;
    }
    case 66:
        if (G) {
            FieldObj_UpdateFade(G);
        }
        script->pc = script->pc + 1;
        break;
    case 67:
        if (script->pc[1])
            FieldObj_DarkenAll();
        else
            FieldObj_RestoreColorAll();
        script->pc += 2;
        break;
    case 68: {
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        char *q = (char *)script->pc;
        char *o = (char *)*a;
        if (o) {
            unsigned int n = strlen((const char *)q);
            if (n >= 0x20)
                n = 0x1F;
            memcpy((char *)o + 0x140, q, n);
        }
        int n;
        script->pc = (int *)((char *)script->pc + (((((n = strlen((const char *)q) + 1) + 3) & ~3) / 4) * sizeof(int)));
        break;
    }
    case 69: {
        const char *name = (const char *)(script->pc + 1);
        int n;
        script->pc = (int *)((char *)script->pc + (((((n = strlen(name) + 1) + 3) & ~3) / 4) * sizeof(int)));
        int *q = script->pc;
        int x = q[1];
        int y = q[2];
        int z = q[3];
        script->pc += 4;
        FieldObj_AttachToActor((int *)name, x, y, z);
        break;
    }
    case 70: {
        const char *name = (const char *)(script->pc + 1);
        int n;
        script->pc = (int *)((char *)script->pc + (((((n = strlen(name) + 1) + 3) & ~3) / 4) * sizeof(int)));
        int *q = script->pc;
        int x = q[1];
        script->pc += 2;
        FieldObj_DetachFromActor((int *)name, x);
        break;
    }
    case 71: {
        const char *name = (const char *)(script->pc + 1);
        int n;
        script->pc = (int *)((char *)script->pc + (((((n = strlen(name) + 1) + 3) & ~3) / 4) * sizeof(int)));
        int *q = script->pc;
        int k = q[1];
        float x = ((float *)q)[2];
        float y = ((float *)q)[3];
        float z = ((float *)q)[4];
        int e = q[5];
        Pos3W v(x, y, z);
        FieldObj_MoveByName((int *)name, k, v, e);
        script->pc += 6;
        break;
    }
    case 72: {
        const char *name = (const char *)(script->pc + 1);
        int n;
        script->pc = (int *)((char *)script->pc + (((((n = strlen(name) + 1) + 3) & ~3) / 4) * sizeof(int)));
        int *q = script->pc;
        int k = q[1];
        Pos3W v(((float *)q)[2], ((float *)q)[3], ((float *)q)[4]);
        FieldObj_SetPosByName((int *)name, k, v);
        script->pc += 5;
        break;
    }
    case 73: {
        FO *f = G;
        float v1 = ((float *)script->pc)[1];
        float v2 = ((float *)script->pc)[2];
        float v3 = ((float *)script->pc)[3];
        if (f) {
            f->fadeFrame = 0;
            f->fadeFrames = (int)v3;
            f->a1AC = v1;
            f->alphaFrom = v1;
            f->alphaTo = v2;
            if (f->drawFlags & 4)
                f->drawFlags &= ~4;
            if (v2 == 0.0f)
                f->drawFlags |= 8;
            else
                f->drawFlags &= ~8;
        }
        script->pc += 4;
        break;
    }
    case 74: {
        int id = script->pc[2];
        FO *f = FieldObj_FindById(script->pc[1]);
        if (f) {
            Task *t = (Task *)EffectSystem_CreateWithCallback(id, 1, (unsigned char *)((void (*)())FieldEffect_Add));
            if (t) {
                Vec3 p;
                Vec3 r;
                p.x = f->pos.x;
                p.y = f->pos.y;
                p.z = f->pos.z;
                r.x = f->rx;
                r.y = f->ry;
                r.z = f->rz;
                t->pos = p;
                t->rot = r;
            }
        }
        script->pc += 3;
        break;
    }
    }
    return script->pc;
}
