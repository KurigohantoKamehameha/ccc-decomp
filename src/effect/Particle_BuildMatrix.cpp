#include "game/vec.h"
#include "game/effect_context_funcs.h"
#include "game/mat4_funcs.h"
#include "game/particle.h"
#include "game/effect_texture.h"
#include "game/effect_texture_funcs.h"
#include "game/bone_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/effect_camera_funcs.h"
#include "game/key_anim_funcs.h"
#include "game/effect_time_funcs.h"
#include "game/model_funcs.h"
#include "game/particle_funcs.h"
#include "game/effect_render_globals.h"
struct Bones;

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
void EffectModel_SetFlag(Model *, unsigned char);
void EffectModel_SetAlpha(Model *, float);
void EffectModel_SetColor(Model *, int);
void EffectModel_SetScale(Model *, float, float, float);
void EffectModel_SetRotation(Model *, Node *);
void EffectModel_SetSpeed(Model *, int, float);
void EffectModel_SetPosition(Model *, Vec3 *);
void EffectModel_UpdateMatrix(Model *);
}
#define SCALE()                                                                                                        \
    Mat4_ScaleRow0((Mat4 *)&m, &m, scl.x);                                                                             \
    Mat4_ScaleRow1((Mat4 *)&m, &m, scl.y);                                                                             \
    Mat4_ScaleRow2((Mat4 *)&m, &m, scl.z)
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
    if (((Cfg *)&g_EffectRenderContext)->kind != 11 && MOVING() && !linked &&                                          \
        !((Cfg *)&g_EffectRenderContext)->noScale) {                                                                   \
        if (rel) {                                                                                                     \
            APPLY(&sys->world);                                                                                        \
        } else {                                                                                                       \
            APPLY(&sys->view);                                                                                         \
        }                                                                                                              \
    }

static inline void TexSize(Key *key, signed char id, int *w, int *h)
{
    for (int i = 0; i < key->count; i++)
        if (EffectTexture_GetId(key->imgs[i]) == id)
            EffectTexture_GetSize(key->imgs[i], w, h);
}

static inline Mat44A *CopyMat(Mat44A *dest, const Mat44A *src)
{
    if (dest) {
        *dest = *src;
        return dest;
    }
    return 0;
}

float Particle_BuildMatrix(Particle *particle, Mat44A *out, int arg2)
{
    float radius = 0.0f;
    if (!(particle->flags & 0x20)) {
        Mat44A m, n;
        Vec3 pos, scl, offset;
        Mat44A a;
        int w, h;
        Mat44A *cam = 0;
        Mat44A *post = 0;
        Mat44A *par = 0;
        int space = ((Cfg *)&g_EffectRenderContext)->space;
        int hasOfs = KeyAnim_IsFlag4((KeyAnim *)particle->offsetAnim);
        int ofsScale = (hasOfs != 0) & (((Cfg *)&g_EffectRenderContext)->ofsScale != 0);
        int linked = 0;
        int rel = 0;
        Vfpu_Vec3Set(&pos, 0.0f, 0.0f, 0.0f);
        Vfpu_Vec3Set(&scl, 1.0f, 1.0f, 1.0f);
        Vfpu_Vec3Set(&offset, 1.0f, 1.0f, 1.0f);
        Sys *sys = (Sys *)EffectContext_GetEffect();
        Vec3 *scale = &particle->scale;
        Vec3 *oofs = &particle->offset;
        Vfpu_Mat4Identity(&m);
        Vfpu_Mat4Identity(&n);
        Vfpu_Mat4Identity(out);
        pos = particle->position;
        if (((Cfg *)&g_EffectRenderContext)->follow) {
            rel = 1;
            if (!((Cfg *)&g_EffectRenderContext)->noScale)
                Vfpu_Vec3Mul(&pos, &pos, &sys->scale);
            switch (((Cfg *)&g_EffectRenderContext)->kind) {
            case 6: {
                Particle *parent = (Particle *)ParticlePool_Get(particle->parent);
                if (parent) {
                    int id = parent->node;
                    if (id >= 0) {
                        Node *node = (Node *)ParticlePool_GetMatrixOrNull(id);
                        Vec3 t;
                        float x = node->mat.m[3][0], y = node->mat.m[3][1], z = node->mat.m[3][2];
                        Vfpu_Vec3Set(&t, x, y, z);
                        Vfpu_Vec3Add(&pos, &pos, &t);
                        if (((Cfg *)&g_EffectRenderContext)->follow == 2 && space != 7) {
                            Vfpu_Mat4Copy(&a, &node->mat);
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
                if (((Cfg *)&g_EffectRenderContext)->follow == 1) {
                    Vec3 t;
                    EffectCamera_GetEye(&t);
                    Vfpu_Vec3Add(&pos, &t, &pos);
                } else if (((Cfg *)&g_EffectRenderContext)->follow == 2) {
                    Mat44A t;
                    EffectCamera_GetBasis((Mat44 *)&t);
                    Mat4_TransformPoint((float *)&pos, (float *)&pos, (float *)&t);
                    Vfpu_Mat4Copy(&a, &t);
                    par = &a;
                }
                break;
            case 21:
                if (sys->bones) {
                    if (((Cfg *)&g_EffectRenderContext)->follow == 1) {
                        Vec4A t;
                        Model_GetPosition((Model *)sys->bones, &t);
                        Vfpu_Vec3Add(&pos, (Vec3 *)&t, &pos);
                    } else if (((Cfg *)&g_EffectRenderContext)->follow == 2) {
                        Mat44A t;
                        Model_GetRotation((char **)sys->bones, &t);
                        Mat4_TransformPoint((float *)&pos, (float *)&pos, (float *)&t);
                        Vfpu_Mat4Copy(&a, &t);
                        par = &a;
                    }
                }
                break;
            case 22:
                if (sys->bones) {
                    if (((Cfg *)&g_EffectRenderContext)->follow == 1) {
                        Vec4A t;
                        Model_GetPosition((Model *)sys->bones, &t);
                        pos.x += t.x;
                        pos.z += t.z;
                    } else if (((Cfg *)&g_EffectRenderContext)->follow == 2) {
                        Mat44A t;
                        Model_GetRotation((char **)sys->bones, &t);
                        Vfpu_Mat4Copy(&a, &t);
                        par = &a;
                        a.m[3][1] = 0.0f;
                        Mat4_TransformPoint((float *)&pos, (float *)&pos, (float *)&a);
                    }
                }
                break;
            default:
                if ((unsigned)((Cfg *)&g_EffectRenderContext)->kind >= 26 &&
                    (unsigned)((Cfg *)&g_EffectRenderContext)->kind < 1026) {
                    if (sys->bones) {
                        if (((Cfg *)&g_EffectRenderContext)->follow == 1) {
                            Vec4A t;
                            Bone_LoadPositionOrZero(&t, (int)sys->bones, ((Cfg *)&g_EffectRenderContext)->kind - 26);
                            Vfpu_Vec3Add(&pos, (Vec3 *)&t, &pos);
                        } else if (((Cfg *)&g_EffectRenderContext)->follow == 2) {
                            Mat44A t;
                            Bone_LoadRotation(&t, (int)sys->bones, ((Cfg *)&g_EffectRenderContext)->kind - 26);
                            Mat4_TransformPoint((float *)&pos, (float *)&pos, (float *)&t);
                            Vfpu_Mat4Copy(&a, &t);
                            par = &a;
                        }
                    }
                }
                break;
            }
        } else if (((Cfg *)&g_EffectRenderContext)->kind) {
            Vec3 t;
            Vec3 *org = &particle->origin;
            rel = 1;
            Vfpu_Vec3Sub(&t, &pos, org);
            if (!((Cfg *)&g_EffectRenderContext)->noScale)
                Vfpu_Vec3Mul(&t, &t, &sys->scale);
            Vfpu_Vec3Add(&pos, org, &t);
        }
        switch (((Cfg *)&g_EffectRenderContext)->mode) {
        case 0: {
            int id = particle->texture;
            if (id >= 0)
                TexSize(((Cfg *)&g_EffectRenderContext)->pack, id, &w, &h);
            else {
                w = 1;
                h = 1;
            }
            if (!((Cfg *)&g_EffectRenderContext)->useScale) {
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
            if (((Cfg *)&g_EffectRenderContext)->useScale)
                space = 4;
            break;
        case 1:
            if (MOVING() && !linked && !((Cfg *)&g_EffectRenderContext)->noScale) {
                if (rel)
                    Mat4_TransformPoint((float *)&pos, (float *)&pos, (float *)&sys->world);
                else
                    Mat4_TransformPoint((float *)&pos, (float *)&pos, (float *)&sys->view);
            }
            Vfpu_Mat4Translate(out, out, &pos);
            return radius;
        case 4:
        case 6:
            scl = *scale;
            {
                int v = 4;
                if (!((Cfg *)&g_EffectRenderContext)->useScale)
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
            cam = (Mat44A *)EffectContext_GetInverseView();
            break;
        case 2:
        case 3:
            cam = (Mat44A *)EffectContext_GetWorldView();
            break;
        case 4:
            if (rel && !((Cfg *)&g_EffectRenderContext)->noScale)
                Vfpu_Vec3Mul(&scl, &scl, &sys->scale);
            break;
        case 5:
            post = (Mat44A *)EffectContext_GetRotX();
            if (rel && !((Cfg *)&g_EffectRenderContext)->noScale)
                Vfpu_Vec3Mul(&scl, &scl, &sys->scale);
            break;
        case 6:
            post = (Mat44A *)EffectContext_GetRotY();
            if (rel && !((Cfg *)&g_EffectRenderContext)->noScale)
                Vfpu_Vec3Mul(&scl, &scl, &sys->scale);
            break;
        case 7:
            break;
        }
        if (cam) {
            if ((sys->flags & 4) && !((Cfg *)&g_EffectRenderContext)->noScale)
                Vfpu_Vec3Mul(&scl, &scl, &sys->scale);
            if (space == 0 || space == 2) {
                if ((sys->flags & 4) && !rel && !((Cfg *)&g_EffectRenderContext)->noScale)
                    Vfpu_Vec3Mul(&pos, &pos, &sys->scale);
                if (hasOfs) {
                    if (ofsScale) {
                        Vec3 t;
                        t.x = scale->x;
                        t.y = scale->y;
                        t.z = scale->z;
                        Vfpu_Vec3Mul(&offset, oofs, &t);
                        Mat4_TransformDir((float *)&offset, (float *)&offset, (float *)((Mat44A *)&particle->matrix));
                    } else {
                        Mat4_TransformDir((float *)&offset, (float *)oofs, (float *)((Mat44A *)&particle->matrix));
                    }
                    Vfpu_Vec3Add(&pos, &pos, &offset);
                    SCALE();
                    Vfpu_Mat4Mul(out, cam, &m);
                } else {
                    SCALE();
                    Vfpu_Mat4Mul(&n, ((Mat44A *)&particle->matrix), &m);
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
                        Vfpu_Vec3Mul(&offset, oofs, &t);
                        Mat4_TransformDir((float *)&offset, (float *)&offset, (float *)((Mat44A *)&particle->matrix));
                    } else {
                        Mat4_TransformDir((float *)&offset, (float *)oofs, (float *)((Mat44A *)&particle->matrix));
                    }
                }
                SCALE();
                Vfpu_Mat4Mul(&n, ((Mat44A *)&particle->matrix), &m);
                if (hasOfs) {
                    n.m[3][0] = offset.x;
                    n.m[3][1] = offset.y;
                    n.m[3][2] = offset.z;
                }
                Vfpu_Mat4Mul(out, cam, &n);
                PLACE();
            }
        } else {
            if (hasOfs) {
                if (ofsScale) {
                    Vec3 v;
                    Vec4A parent;
                    Vec3 t;
                    t.x = scale->x;
                    t.y = scale->y;
                    t.z = scale->z;
                    Vfpu_Vec3Mul(&v, oofs, &t);
                    float x = v.x, y = v.y, z = v.z;
                    Vfpu_Vec4Set(&parent, x, y, z, 1.0f);
                    Vfpu_Mat4Translate(&m, &m, &parent);
                    Vfpu_Mat4Mul(&n, ((Mat44A *)&particle->matrix), &m);
                    Vfpu_Mat4Identity(&m);
                    SCALE();
                    Vfpu_Mat4Mul(out, &n, &m);
                } else {
                    Vec4A parent;
                    Vfpu_Vec4Set(&parent, oofs->x, oofs->y, oofs->z, 1.0f);
                    SCALE();
                    Vfpu_Mat4Translate(&n, &m, &parent);
                    Vfpu_Mat4Mul(out, ((Mat44A *)&particle->matrix), &n);
                }
                if (post)
                    Vfpu_Mat4Mul(out, out, post);
            } else {
                SCALE();
                if (post) {
                    Vfpu_Mat4Mul(&n, ((Mat44A *)&particle->matrix), post);
                    Vfpu_Mat4Mul(out, &n, &m);
                } else if (((Model *)particle->model) && ((Cfg *)&g_EffectRenderContext)->mode == 2) {
                    Vfpu_Mat4Copy(out, ((Mat44A *)&particle->matrix));
                } else {
                    Vfpu_Mat4Mul(out, ((Mat44A *)&particle->matrix), &m);
                }
            }
            PLACE();
        }
        if (((Cfg *)&g_EffectRenderContext)->emitter->flags & 0x10)
            out->m[3][2] = 0.0f;
        if (scl.x > scl.y)
            radius = scl.x;
        else
            radius = scl.y;
        radius *= 1.5f;
    }
    if ((particle->flags & 0x20) && out)
        CopyMat(out, ((Mat44A *)&particle->matrix));
    if (((Model *)particle->model) && ((Cfg *)&g_EffectRenderContext)->mode == 2) {
        if ((((Sys *)EffectContext_GetEffect())->flags & 0x2000) || EffectSystem_IsPaused())
            EffectModel_SetFlag(((Model *)particle->model), 1);
        else
            EffectModel_SetFlag(((Model *)particle->model), 0);
        Mat44A work[14];
        Vec3 last;
        Node *node = (Node *)ParticlePool_GetMatrix(particle->node);
        EffectModel_SetAlpha(((Model *)particle->model), node->c[3] / 255.0f);
        unsigned int color;
        Model *model = ((Model *)particle->model);
        color = node->c[1] << 8 | node->c[0];
        color |= node->c[3] << 24;
        color |= node->c[2] << 16;
        EffectModel_SetColor(model, color);
        EffectModel_SetScale(((Model *)particle->model), node->mat.m[3][0], node->mat.m[3][1], node->mat.m[3][2]);
        EffectModel_SetRotation(((Model *)particle->model), node);
        EffectModel_SetSpeed(((Model *)particle->model), particle->motionId, EffectTime_GetStep());
        EffectModel_SetPosition(((Model *)particle->model), &particle->scale);
        EffectModel_UpdateMatrix(((Model *)particle->model));
    }
    return radius;
}
