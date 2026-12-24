#include "game/vec.h"
#include "game/particle.h"
#include "game/effect_texture.h"
struct Bones;
struct Model;

struct Key {
    char p0[0xC];
    EffectTexture **imgs;
    char p10[0x1F - 0x10];
    unsigned char count;
    char p20[0xD4 - 0x20];
    signed char flags;
};

struct Cfg {
    Key *emitter;
    Key *pack;
    int mode;
    int kind;
    int space;
    unsigned char follow;
    int noScale;
    int ofsScale;
    int useScale;
};

struct Sys {
    char p0[0x10];
    Mat44A view;
    Mat44A world;
    short flags;
    char p92[0xF8 - 0x92];
    Bones *bones;
    char pFC[0x120 - 0xFC];
    Vec3 scale;
};

struct Node {
    Mat44A mat;
    unsigned char c[4];
};

extern "C" {
extern Cfg g_EffectRenderContext;
int KeyAnim_IsFlag4(void *);
Sys *EffectContext_GetEffect(void);
Vec3 *Vfpu_Vec3Set(Vec3 *, float, float, float);
Vec4A *Vfpu_Vec4Set(Vec4A *, float, float, float, float);
void Vfpu_Vec3Mul(Vec3 *, const Vec3 *, const Vec3 *);
void Vfpu_Mat4Identity(Mat44A *);
void Vfpu_Mat4Mul(Mat44A *, const Mat44A *, const Mat44A *);
void Vfpu_Vec3Add(Vec3 *, const Vec3 *, const Vec3 *);
void Vfpu_Vec3Sub(Vec3 *, const Vec3 *, const Vec3 *);
Particle *ParticlePool_Get(int);
Node *ParticlePool_GetMatrixOrNull(int);
Node *ParticlePool_GetMatrix(int);
void Vfpu_Mat4Copy(Mat44A *, const Mat44A *);
void Vfpu_Mat4Orthonormalize(Mat44A *, const Mat44A *);
void EffectCamera_GetEye(Vec3 *);
void EffectCamera_GetBasis(Mat44A *);
void Mat4_TransformPoint(Vec3 *, const Vec3 *, const Mat44A *);
void Mat4_TransformDir(Vec3 *, const Vec3 *, const Mat44A *);
void Model_GetPosition(Bones *, Vec4A *);
void Model_GetRotation(Bones *, Mat44A *);
void Bone_LoadPositionOrZero(Vec4A *, Bones *, int);
void Bone_LoadRotation(Mat44A *, Bones *, int);
signed char EffectTexture_GetId(EffectTexture *);
void EffectTexture_GetSize(EffectTexture *, int *, int *);
void Vfpu_Mat4Translate(Mat44A *, const Mat44A *, const void *);
void Vfpu_Mat4TransformVec4(void *, const Mat44A *, const void *);
Mat44A *EffectContext_GetInverseView(void);
Mat44A *EffectContext_GetWorldView(void);
Mat44A *EffectContext_GetRotX(void);
Mat44A *EffectContext_GetRotY(void);
void Mat4_ScaleRow0(Mat44A *, const Mat44A *, float);
void Mat4_ScaleRow1(Mat44A *, const Mat44A *, float);
void Mat4_ScaleRow2(Mat44A *, const Mat44A *, float);
int EffectSystem_IsPaused(void);
void EffectModel_SetFlag(Model *, unsigned char);
void EffectModel_SetAlpha(Model *, float);
void EffectModel_SetColor(Model *, int);
void EffectModel_SetScale(Model *, float, float, float);
void EffectModel_SetRotation(Model *, Node *);
float EffectTime_GetStep(void);
void EffectModel_SetSpeed(Model *, int, float);
void EffectModel_SetPosition(Model *, Vec3 *);
void EffectModel_UpdateMatrix(Model *);
}
#define SCALE()                                                                                                        \
    Mat4_ScaleRow0(&m, &m, scl.x);                                                                                     \
    Mat4_ScaleRow1(&m, &m, scl.y);                                                                                     \
    Mat4_ScaleRow2(&m, &m, scl.z)
#define MOVING() ((sys->flags & 1) || (sys->flags & 2) || (sys->flags & 4) || (sys->flags & 0x20))
#define APPLY(M)                                                                                                       \
    if (cam)                                                                                                           \
        Vfpu_Mat4TransformVec4(out->m[3], M, out->m[3]);                                                               \
    else                                                                                                               \
        Vfpu_Mat4Mul(out, M, out)
#define PLACE()                                                                                                        \
    {                                                                                                                  \
        Mat44A u[3];                                                                                                   \
        Vec4A uv[3];                                                                                                   \
    }                                                                                                                  \
    if (par) {                                                                                                         \
        par->m[3][0] = 0.0f;                                                                                           \
        par->m[3][1] = 0.0f;                                                                                           \
        par->m[3][2] = 0.0f;                                                                                           \
        Vfpu_Mat4Mul(out, par, out);                                                                                   \
    }                                                                                                                  \
    out->m[3][0] += pos.x;                                                                                             \
    out->m[3][1] += pos.y;                                                                                             \
    out->m[3][2] += pos.z;                                                                                             \
    if (g_EffectRenderContext.kind != 11 && MOVING() && !linked && !g_EffectRenderContext.noScale) {                   \
        if (rel) {                                                                                                     \
            APPLY(&sys->world);                                                                                        \
        } else {                                                                                                       \
            APPLY(&sys->view);                                                                                         \
        }                                                                                                              \
    }

static inline void TexSize(Key *k, signed char id, int *w, int *h)
{
    for (int i = 0; i < k->count; i++)
        if (EffectTexture_GetId(k->imgs[i]) == id)
            EffectTexture_GetSize(k->imgs[i], w, h);
}

static inline Mat44A *CopyMat(Mat44A *d, const Mat44A *src)
{
    if (d) {
        *d = *src;
        return d;
    }
    return 0;
}

extern "C" float Particle_BuildMatrix(Particle *o, Mat44A *out, int arg2)
{
    float r = 0.0f;
    if (!(o->flags & 0x20)) {
        Mat44A m, n;
        Vec3 pos, scl, ofs;
        Mat44A a;
        int w, h;
        Mat44A *cam = 0;
        Mat44A *post = 0;
        Mat44A *par = 0;
        int space = g_EffectRenderContext.space;
        int hasOfs = KeyAnim_IsFlag4(o->offsetAnim);
        int ofsScale = (hasOfs != 0) & (g_EffectRenderContext.ofsScale != 0);
        int linked = 0;
        int rel = 0;
        Vfpu_Vec3Set(&pos, 0.0f, 0.0f, 0.0f);
        Vfpu_Vec3Set(&scl, 1.0f, 1.0f, 1.0f);
        Vfpu_Vec3Set(&ofs, 1.0f, 1.0f, 1.0f);
        Sys *sys = EffectContext_GetEffect();
        Vec3 *scale = &o->scale;
        Vec3 *oofs = &o->offset;
        Vfpu_Mat4Identity(&m);
        Vfpu_Mat4Identity(&n);
        Vfpu_Mat4Identity(out);
        pos = o->position;
        if (g_EffectRenderContext.follow) {
            rel = 1;
            if (!g_EffectRenderContext.noScale)
                Vfpu_Vec3Mul(&pos, &pos, &sys->scale);
            switch (g_EffectRenderContext.kind) {
            case 6: {
                Particle *q = ParticlePool_Get(o->parent);
                if (q) {
                    int id = q->node;
                    if (id >= 0) {
                        Node *p = ParticlePool_GetMatrixOrNull(id);
                        Vec3 t;
                        float x = p->mat.m[3][0], y = p->mat.m[3][1], z = p->mat.m[3][2];
                        Vfpu_Vec3Set(&t, x, y, z);
                        Vfpu_Vec3Add(&pos, &pos, &t);
                        if (g_EffectRenderContext.follow == 2 && space != 7) {
                            Vfpu_Mat4Copy(&a, &p->mat);
                            Vfpu_Mat4Orthonormalize(&a, &a);
                            par = &a;
                        }
                        linked = 1;
                    }
                }
                break;
            }
            case 17:
            case 18:
                if (g_EffectRenderContext.follow == 1) {
                    Vec3 t;
                    EffectCamera_GetEye(&t);
                    Vfpu_Vec3Add(&pos, &t, &pos);
                } else if (g_EffectRenderContext.follow == 2) {
                    Mat44A t;
                    EffectCamera_GetBasis(&t);
                    Mat4_TransformPoint(&pos, &pos, &t);
                    Vfpu_Mat4Copy(&a, &t);
                    par = &a;
                }
                break;
            case 21:
                if (sys->bones) {
                    if (g_EffectRenderContext.follow == 1) {
                        Vec4A t;
                        Model_GetPosition(sys->bones, &t);
                        Vfpu_Vec3Add(&pos, (Vec3 *)&t, &pos);
                    } else if (g_EffectRenderContext.follow == 2) {
                        Mat44A t;
                        Model_GetRotation(sys->bones, &t);
                        Mat4_TransformPoint(&pos, &pos, &t);
                        Vfpu_Mat4Copy(&a, &t);
                        par = &a;
                    }
                }
                break;
            case 22:
                if (sys->bones) {
                    if (g_EffectRenderContext.follow == 1) {
                        Vec4A t;
                        Model_GetPosition(sys->bones, &t);
                        pos.x += t.x;
                        pos.z += t.z;
                    } else if (g_EffectRenderContext.follow == 2) {
                        Mat44A t;
                        Model_GetRotation(sys->bones, &t);
                        Vfpu_Mat4Copy(&a, &t);
                        par = &a;
                        a.m[3][1] = 0.0f;
                        Mat4_TransformPoint(&pos, &pos, &a);
                    }
                }
                break;
            default:
                if ((unsigned)g_EffectRenderContext.kind >= 26 && (unsigned)g_EffectRenderContext.kind < 1026) {
                    if (sys->bones) {
                        if (g_EffectRenderContext.follow == 1) {
                            Vec4A t;
                            Bone_LoadPositionOrZero(&t, sys->bones, g_EffectRenderContext.kind - 26);
                            Vfpu_Vec3Add(&pos, (Vec3 *)&t, &pos);
                        } else if (g_EffectRenderContext.follow == 2) {
                            Mat44A t;
                            Bone_LoadRotation(&t, sys->bones, g_EffectRenderContext.kind - 26);
                            Mat4_TransformPoint(&pos, &pos, &t);
                            Vfpu_Mat4Copy(&a, &t);
                            par = &a;
                        }
                    }
                }
                break;
            }
        } else if (g_EffectRenderContext.kind) {
            Vec3 t;
            Vec3 *org = &o->origin;
            rel = 1;
            Vfpu_Vec3Sub(&t, &pos, org);
            if (!g_EffectRenderContext.noScale)
                Vfpu_Vec3Mul(&t, &t, &sys->scale);
            Vfpu_Vec3Add(&pos, org, &t);
        }
        switch (g_EffectRenderContext.mode) {
        case 0: {
            int id = o->texture;
            if (id >= 0)
                TexSize(g_EffectRenderContext.pack, id, &w, &h);
            else {
                w = 1;
                h = 1;
            }
            if (!g_EffectRenderContext.useScale) {
                scl.x = scale->x;
                scl.y = scale->y;
                scl.z = scale->z;
            } else {
                scl.x = scale->x;
                scl.y = scale->y;
                scl.z = scale->z;
                space = 4;
            }
            break;
        }
        case 2:
            scl.x = 1.0f;
            scl.y = 1.0f;
            scl.z = 1.0f;
            if (g_EffectRenderContext.useScale)
                space = 4;
            break;
        case 1:
            if (MOVING() && !linked && !g_EffectRenderContext.noScale) {
                if (rel)
                    Mat4_TransformPoint(&pos, &pos, &sys->world);
                else
                    Mat4_TransformPoint(&pos, &pos, &sys->view);
            }
            Vfpu_Mat4Translate(out, out, &pos);
            return r;
        case 4:
        case 6:
            scl = *scale;
            {
                int v = 4;
                if (!g_EffectRenderContext.useScale)
                    v = 0;
                space = v;
            }
            break;
        case 5:
            scl.x = 1.0f;
            scl.y = 1.0f;
            scl.z = 1.0f;
            ofsScale = 0;
            break;
        case 7:
            scl.x = 1.0f;
            scl.y = 1.0f;
            break;
        }
        switch (space) {
        case 0:
        case 1:
            cam = EffectContext_GetInverseView();
            break;
        case 2:
        case 3:
            cam = EffectContext_GetWorldView();
            break;
        case 4:
            if (rel && !g_EffectRenderContext.noScale)
                Vfpu_Vec3Mul(&scl, &scl, &sys->scale);
            break;
        case 5:
            post = EffectContext_GetRotX();
            if (rel && !g_EffectRenderContext.noScale)
                Vfpu_Vec3Mul(&scl, &scl, &sys->scale);
            break;
        case 6:
            post = EffectContext_GetRotY();
            if (rel && !g_EffectRenderContext.noScale)
                Vfpu_Vec3Mul(&scl, &scl, &sys->scale);
            break;
        case 7:
            break;
        }
        if (cam) {
            if ((sys->flags & 4) && !g_EffectRenderContext.noScale)
                Vfpu_Vec3Mul(&scl, &scl, &sys->scale);
            if (space == 0 || space == 2) {
                if ((sys->flags & 4) && !rel && !g_EffectRenderContext.noScale)
                    Vfpu_Vec3Mul(&pos, &pos, &sys->scale);
                if (hasOfs) {
                    if (ofsScale) {
                        Vec3 t;
                        t.x = scale->x;
                        t.y = scale->y;
                        t.z = scale->z;
                        Vfpu_Vec3Mul(&ofs, oofs, &t);
                        Mat4_TransformDir(&ofs, &ofs, ((Mat44A *)&o->matrix));
                    } else {
                        Mat4_TransformDir(&ofs, oofs, ((Mat44A *)&o->matrix));
                    }
                    Vfpu_Vec3Add(&pos, &pos, &ofs);
                    SCALE();
                    Vfpu_Mat4Mul(out, cam, &m);
                } else {
                    SCALE();
                    Vfpu_Mat4Mul(&n, ((Mat44A *)&o->matrix), &m);
                    Vfpu_Mat4Mul(out, cam, &n);
                }
                PLACE();
            } else {
                if (hasOfs) {
                    if (ofsScale) {
                        Vec3 t;
                        t.x = scale->x;
                        t.y = scale->y;
                        t.z = scale->z;
                        Vfpu_Vec3Mul(&ofs, oofs, &t);
                        Mat4_TransformDir(&ofs, &ofs, ((Mat44A *)&o->matrix));
                    } else {
                        Mat4_TransformDir(&ofs, oofs, ((Mat44A *)&o->matrix));
                    }
                }
                SCALE();
                Vfpu_Mat4Mul(&n, ((Mat44A *)&o->matrix), &m);
                if (hasOfs) {
                    n.m[3][0] = ofs.x;
                    n.m[3][1] = ofs.y;
                    n.m[3][2] = ofs.z;
                }
                Vfpu_Mat4Mul(out, cam, &n);
                PLACE();
            }
        } else {
            if (hasOfs) {
                if (ofsScale) {
                    Vec3 v;
                    Vec4A q;
                    Vec3 t;
                    t.x = scale->x;
                    t.y = scale->y;
                    t.z = scale->z;
                    Vfpu_Vec3Mul(&v, oofs, &t);
                    float x = v.x, y = v.y, z = v.z;
                    Vfpu_Vec4Set(&q, x, y, z, 1.0f);
                    Vfpu_Mat4Translate(&m, &m, &q);
                    Vfpu_Mat4Mul(&n, ((Mat44A *)&o->matrix), &m);
                    Vfpu_Mat4Identity(&m);
                    SCALE();
                    Vfpu_Mat4Mul(out, &n, &m);
                } else {
                    Vec4A q;
                    Vfpu_Vec4Set(&q, oofs->x, oofs->y, oofs->z, 1.0f);
                    SCALE();
                    Vfpu_Mat4Translate(&n, &m, &q);
                    Vfpu_Mat4Mul(out, ((Mat44A *)&o->matrix), &n);
                }
                if (post)
                    Vfpu_Mat4Mul(out, out, post);
            } else {
                SCALE();
                if (post) {
                    Vfpu_Mat4Mul(&n, ((Mat44A *)&o->matrix), post);
                    Vfpu_Mat4Mul(out, &n, &m);
                } else if (((Model *)o->model) && g_EffectRenderContext.mode == 2) {
                    Vfpu_Mat4Copy(out, ((Mat44A *)&o->matrix));
                } else {
                    Vfpu_Mat4Mul(out, ((Mat44A *)&o->matrix), &m);
                }
            }
            PLACE();
        }
        if (g_EffectRenderContext.emitter->flags & 0x10)
            out->m[3][2] = 0.0f;
        if (scl.x > scl.y)
            r = scl.x;
        else
            r = scl.y;
        r *= 1.5f;
    }
    if ((o->flags & 0x20) && out)
        CopyMat(out, ((Mat44A *)&o->matrix));
    if (((Model *)o->model) && g_EffectRenderContext.mode == 2) {
        if ((EffectContext_GetEffect()->flags & 0x2000) || EffectSystem_IsPaused())
            EffectModel_SetFlag(((Model *)o->model), 1);
        else
            EffectModel_SetFlag(((Model *)o->model), 0);
        Mat44A work[14];
        Vec3 last;
        Node *p = ParticlePool_GetMatrix(o->node);
        EffectModel_SetAlpha(((Model *)o->model), p->c[3] / 255.0f);
        unsigned int cc;
        Model *md = ((Model *)o->model);
        cc = p->c[1] << 8 | p->c[0];
        cc |= p->c[3] << 24;
        cc |= p->c[2] << 16;
        EffectModel_SetColor(md, cc);
        EffectModel_SetScale(((Model *)o->model), p->mat.m[3][0], p->mat.m[3][1], p->mat.m[3][2]);
        EffectModel_SetRotation(((Model *)o->model), p);
        EffectModel_SetSpeed(((Model *)o->model), o->motionId, EffectTime_GetStep());
        EffectModel_SetPosition(((Model *)o->model), &o->scale);
        EffectModel_UpdateMatrix(((Model *)o->model));
    }
    return r;
}
