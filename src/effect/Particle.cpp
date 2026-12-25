#include "game/particle.h"
#include "game/color_anim_funcs.h"
#include "game/color_keys_funcs.h"
#include "game/effect_camera_funcs.h"
#include "game/effect_context_funcs.h"
#include "game/effect_funcs.h"
#include "game/effect_globals.h"
#include "game/effect_model_funcs.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_render_funcs.h"
#include "game/effect_render_globals.h"
#include "game/effect_screen_funcs.h"
#include "game/effect_time_funcs.h"
#include "game/emitter.h"
#include "game/emitter_funcs.h"
#include "game/emitter_pool_funcs.h"
#include "game/force_anim_funcs.h"
#include "game/force_keys_funcs.h"
#include "game/gfx_vertex.h"
#include "game/key_anim_funcs.h"
#include "game/lens_flare_funcs.h"
#include "game/libc_funcs.h"
#include "game/mat4_funcs.h"
#include "game/math_funcs.h"
#include "game/offset_anim_funcs.h"
#include "game/particle_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/position_keys_funcs.h"
#include "game/psp_funcs.h"
#include "game/random_funcs.h"
#include "game/rot_anim_funcs.h"
#include "game/rotation_keys_funcs.h"
#include "game/scale_anim_funcs.h"
#include "game/scale_keys_funcs.h"
#include "game/speed_anim_funcs.h"
#include "game/texture_anim_funcs.h"
#include "game/trail_funcs.h"
#include "game/uv_anim_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"
#include "game/zoom_blur.h"

extern "C" {
extern Vec4 D_08A2A3C0[4];
double func_08994908(double, double);
extern Vec4A D_08A1F7BC;
extern Vec4A D_08A1F7B0;
int func_08956138(char *);
}

void Particle_GetForceLocal(Particle *particle, Vec3 *out, float s)
{
    float m[16];
    struct Vec3 v;
    Vfpu_QuatToMat4((Mat4 *)m, &particle->quaternion);
    Mat4_TransformDir((float *)&v, (const float *)&particle->force, m);
    Vfpu_Vec3Scale(out, &v, s);
}

void Particle_GetForceRotated(Particle *particle, Vec3 *out, float s)
{
    float m[16], r[16];
    struct Vec3 v;
    Vfpu_QuatToMat4((Mat4 *)m, &particle->quaternion);
    sceVfpuMatrix4RotZ(r, r, particle->forceAngle);
    Vfpu_Mat4Mul(m, m, r);
    Mat4_TransformDir((float *)&v, (const float *)&particle->force, m);
    Vfpu_Vec3Scale(out, &v, s);
}

void Particle_CheckVisibleStub(Particle *particle, unsigned char *arg1, float arg2, float arg3, float arg4)
{
}

typedef struct D {
    unsigned char c[4];
} D;

int Particle_CheckVisibleModel(Particle *particle, Emitter *emitter, Mat4 *m)
{
    if ((emitter->flags & 0x40) || (emitter->flags & 0x80)) {
        D *d = (D *)ParticlePool_GetColor(particle->node);
        Mat4 w, v;
        Vfpu_Mat4Mul(&w, EffectCamera_GetView(&v), m);
        Emitter_ApplyDepthFade(emitter, w.m[14], &d->c[3]);
        if (d->c[3] == 0) {
            if (particle->model)
                EffectModel_SetVisible((EffectModel *)particle->model, 0);
            return 0;
        }
    }
    if (particle->model)
        EffectModel_SetVisible((EffectModel *)particle->model, (unsigned int)(particle->flags & 8) >> 3);
    return 1;
}

struct ParticleView {
    char p[0x30];
    Vec3 pos;
};

int Particle_CheckVisibleScreen(Particle *particle, Emitter *emitter, ParticleView *o)
{
    if (emitter->flags2 & 1)
        Particle_CheckVisibleStub(
            particle, (unsigned char *)ParticlePool_GetColor(particle->node), o->pos.x, o->pos.y, o->pos.z);
    if (PositionKeys_GetAttachKind(((char *)emitter->positionKeys)) == 0xC) {
        Vec3 r, t;
        float x = o->pos.x, y = o->pos.y, z = o->pos.z;
        Vfpu_Vec3Set(&t, x, y, z);
        EffectCamera_ProjectPoint(&r, &t);
        o->pos.x = r.x;
        o->pos.y = r.y;
        o->pos.z = r.z;
    }
    return 1;
}

typedef struct Obj {
    char pad0[0x30];
    float x;
    float y;
    float z;
} Obj;

int Particle_GetDepth(int a, Emitter *emitter, int *oArg, float *depth)
{
    int b = (int)emitter;
    Obj *object = (Obj *)oArg;
    Vec4 v;
    Mat4 m;
    EffectCamera_GetView(&m);
    Vfpu_Vec3Set(&v, object->x, object->y, object->z);
    Mat4_TransformPoint((float *)&v, (const float *)&v, (const float *)&m);
    if (depth != 0)
        *depth = v.z;
    return 1;
}

void Particle_DrawQuad(Particle *p0, Emitter *p1, void *p2)
{
    unsigned int n = 0;
    int m = 0;
    int k;
    if (p0->texture >= 0) {
        EffectPack_BindTexture((EffectPack *)p2, p0->texture, 0, p1->textureWrap);
        n = 1;
    }
    if (p0->previousTexture >= 0) {
        if (n == 0)
            m = 1;
        n = (n + 1) & 0xFF;
    }
    EffectRender_SetDepthTest(p0, KeyAnim_IsFlag4((KeyAnim *)(&((signed char *)&p0->matrix)[0xC0])));
    if (g_EffectTexCount != n)
        g_EffectTexCount = n;
    if (D_08AF08B0 != m)
        D_08AF08B0 = m;
    k = ParticlePool_GetMatrix(p0->node);
    Particle_DrawShape(p0, n, p0->node & 0xFFFF, (void *)k);
}

typedef struct T1 {
    signed char pad0[0xC];
    int fC;
    signed char pad10[0xF];
    unsigned char f1F;
} T1;

void Particle_DrawPoint(Particle *p0, int p1, int p2)
{
    short temp_a0;
    unsigned int n;
    EffectContext_GetEffect();
    temp_a0 = p0->texture;
    n = 0;
    if (temp_a0 >= 0) {
        EffectPack_BindTexture((EffectPack *)((T1 *)p2), (int)temp_a0, 0, *((int *)(((signed char *)p1) + 0xF4)));
        n = 1;
    }
    if (p0->previousTexture >= 0) {
        n = (n + 1) & 0xFF;
    }
    EffectRender_SetDepthTest(p0, KeyAnim_IsFlag4((KeyAnim *)(&((signed char *)&p0->matrix)[0xC0])));
    if (g_EffectTexCount != n) {
        g_EffectTexCount = n;
    }
    Particle_DrawPointShape((int)p0, (int)n, p0->node & 0xFFFF);
}

void Particle_DrawModel(Particle *p0, Emitter *emitter, int arg2)
{
    ParticlePool_GetMatrix(p0->node);
    if (((int)p0->model) == 0) {
        return;
    }
    EffectModel_Draw((EffectModel *)p0->model);
}

struct U {
    char p[0x30];
    float x, y, z;
};

void Particle_DrawPointShape(int a, int k, unsigned short id)
{
    struct U *u = (U *)ParticlePool_GetMatrixOrNull((short)id);
    switch (k) {
    case 0: {
        void *v = sceGuGetMemory(0xC);
        Vfpu_Vec3Set(v, u->x, u->y, u->z);
        sceGuDrawArray(0, (void *)0x180, 1, 0, v);
    } break;
    case 1: {
        void *v = sceGuGetMemory(0xC);
        Vfpu_Vec3Set(v, u->x, u->y, u->z);
        sceGuDrawArray(0, (void *)0x180, 1, 0, v);
    } break;
    }
}

void Particle_InitBurst(Particle *particle, void *arg1)
{
    particle->textureTime = Random_FloatSigned() * 360.0f;
    particle->textureStep = Random_Sign() * 3.0f;
    particle->distortU = Random_Float01();
    particle->distortV = Random_Float01();
}

void Particle_InitTrail(int param_1, void *arg1)
{
    unsigned int uVar1;
    int new_var;
    unsigned char auStack_20[12];
    new_var = 0x1e;
    *((unsigned char *)(param_1 + 0x23c)) = (*((char *)(param_1 + 0x23c))) | 8;
    if (1) {
        sceVfpuMemcpy((unsigned int *)auStack_20, (const unsigned int *)(param_1 + 0xb4), 0xc);
        uVar1 = (unsigned int)Trail_New(new_var, (const Vec3 *)auStack_20);
        *((int *)(param_1 + 0x1a4)) = uVar1;
        return;
    }
}

void Particle_UpdateSpin(Particle *rotation, Emitter *emitter)
{
    rotation->textureTime += rotation->textureStep;
    if (rotation->textureTime < -360.0f)
        rotation->textureTime += 360.0f;
    if (!(rotation->textureTime <= 360.0f))
        rotation->textureTime -= 360.0f;
}

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

void Particle_AddLight(Particle *particle, Emitter *emitter)
{
    Vec3 v, c;
    float s = particle->scale.x;
    if (particle->scale.x != 0.0f) {
        int r = particle->red * particle->lightRed;
        int g = particle->green * particle->lightGreen;
        int b = particle->blue * particle->lightBlue;
        {
            int r1 = MIN(MAX(r, 0), 255);
            int g1 = MIN(MAX(g, 0), 255);
            int b1 = MIN(MAX(b, 0), 255);
            c.x = r1 * (1.0f / 255.0f);
            c.y = g1 * (1.0f / 255.0f);
            c.z = b1 * (1.0f / 255.0f);
        }
        {
            float q = particle->scale.x * particle->scale.x;
            Particle_GetWorldPos(particle, &v);
            Effect_AddLight((Effect *)EffectContext_GetEffect(), &v, &c, q);
        }
    }
}

void Particle_MarkTrailDirty(Particle *particle, Emitter *emitter)
{
    Trail_MarkDirty((Trail *)particle->model);
}

void Particle_BuildFlare(void *o, Emitter *emitter)
{
    LensFlare_Build(emitter);
}

void Particle_UpdateBlur(void *o, Emitter *emitter)
{
    Particle_UpdateBlurStub((int)emitter);
}

struct S1;

struct S1 {
    char pad0[0x1A4];
    int model;
    int motionId;
    char pad1AC[0x90];
    short state;
    short node;
    short next;
    short parent;
};

void Particle_Clear(Particle *particle)
{
    S1 *p0 = (S1 *)particle;
    sceVfpuMemset((unsigned char *)p0, 0, 0x250);
    Vfpu_Mat4Identity(p0);
    Vfpu_Mat4Identity((S1 *)((char *)p0 + 64));
    p0->model = 0;
    p0->motionId = 0;
    p0->state = 0;
    p0->node = -1;
    p0->next = -1;
    p0->parent = -1;
}

void Particle_Draw(Particle *particle, Emitter *emitter, int a)
{
    if (particle->flags & 8) {
        switch (emitter->kind) {
        case 0:
            Particle_DrawQuad(particle, emitter, (void *)a);
            break;
        case 1:
            Particle_DrawPoint(particle, (int)emitter, a);
            break;
        case 2:
            Particle_DrawModel(particle, emitter, a);
            break;
        case 5:
            Particle_DrawTrail(particle, emitter, (void *)a);
            break;
        case 3:
        case 4:
        case 6:
        case 7:
            break;
        }
    }
    particle->flags &= ~0x10;
}

typedef struct Img {
    char pad[0x40];
    unsigned char c[4];
} Img;

typedef struct Mesh {
    char pad[0xEC];
    TexColorVertex *v;
} Mesh;

void Particle_BuildQuad(Particle *particle, Emitter *emitter, unsigned int idx)
{
    Vec4 q[4];
    Img *img;
    unsigned int i = 0;
    memcpy(q, D_08A2A3C0, sizeof(q));
    img = (Img *)ParticlePool_GetMatrix(particle->node);
    for (; i < 4; i++) {
        Vfpu_Mat4TransformVec4(&q[i], img, &q[i]);
        ((Mesh *)emitter)->v[idx + i].x = q[i].x;
        ((Mesh *)emitter)->v[idx + i].y = q[i].y;
        ((Mesh *)emitter)->v[idx + i].z = q[i].z;
        ((Mesh *)emitter)->v[idx + i].color = (img->c[1] << 8 | img->c[0]) | (img->c[3] << 24 | img->c[2] << 16);
    }
    ((Mesh *)emitter)->v[idx].u = 0.0f;
    ((Mesh *)emitter)->v[idx].v = 0.0f;
    ((Mesh *)emitter)->v[idx + 1].u = 0.0f;
    ((Mesh *)emitter)->v[idx + 1].v = 1.0f;
    ((Mesh *)emitter)->v[idx + 2].u = 1.0f;
    ((Mesh *)emitter)->v[idx + 2].v = 0.0f;
    ((Mesh *)emitter)->v[idx + 3].u = 1.0f;
    ((Mesh *)emitter)->v[idx + 3].v = 1.0f;
}

void Particle_DrawBlur(Particle *particle, Emitter *emitter, int arg2)
{
    if (!emitter || !particle) {
        return;
    }
    int mode = ColorKeys_GetBlend((void *)(*(int *)&emitter->colorKeys));
    if (mode == 0) {
        sceGuBlendFunc(0, 2, 3, 0, 0);
    } else if (mode == 1) {
        sceGuBlendFunc(0, 2, 10, 0, 0xFFFFFFFF);
    } else if (mode == 2) {
        sceGuBlendFunc(2, 2, 10, 0, 0xFFFFFFFF);
    } else if (mode == 3) {
        sceGuBlendFunc(0, 2, 1, 0, 0);
    }
    Vec2 v2 = (*(Vec2 *)&emitter->direction.spreadAngle);
    Vec2 *pv2 = &v2;
    int x0 = (int)v2.x;
    int x1 = (int)(v2.y + v2.x);
    int c0 = particle->red;
    int c1 = particle->green;
    int c2 = particle->blue;
    int c3 = particle->alpha;
    int id = emitter->rate.count;
    Vec3 v3 = particle->scale;
    Vec3 *pv3 = &v3;
    float px = v3.x;
    float py = v3.y;
    float pz = v3.z;
    float sx = 1.0f;
    float sy = 1.0f;
    void *tex = emitter->scaleKeys;
    if (tex) {
        sx = ScaleKeys_GetRandomX(tex);
        sy = ScaleKeys_GetRandomY((char *)tex);
    }
    float u0 = emitter->position.position.x;
    float u1 = emitter->position.position.y;
    ZoomBlur p;
    p.count = id;
    p.alphaStart = x0;
    p.alphaEnd = x1;
    p.red = c0;
    p.green = c1;
    p.blue = c2;
    p.alpha = c3;
    p.startScaleX = px;
    p.startScaleY = py;
    p.textureScale = pz;
    p.scaleX = sx;
    p.scaleY = sy;
    p.offsetX = u0;
    p.offsetY = u1;
    EffectScreen_DrawZoomBlur(&p);
}

typedef struct __attribute__((aligned(16))) Mat {
    float m[12];
    float x, y, z, w;
} Mat;

typedef struct Spr {
    int r, g, b, a;
    float x, y, z, u, v;
} Spr;

typedef struct Node {
    char pad0[0x30];
    float x, y, z;
    char pad3C[0x98];
    signed char flags;
} Node;

void Particle_DrawKind9(Particle *particle, Emitter *emitter, int arg2)
{
    Spr d;
    float x = 0.0f, y = x, z = y;
    if (particle && (Node *)emitter) {
        Node *node = (Node *)ParticlePool_GetMatrix(particle->node);
        if (!(((Node *)emitter)->flags & 0x10)) {
            Mat a, m, b;
            Vec3 v;
            float s;
            Vfpu_Mat4Identity(&m);
            m.x = node->x;
            m.y = node->y;
            m.z = node->z;
            Vfpu_Mat4Mul(&m, EffectCamera_GetView(&b), &m);
            v.x = m.x;
            v.y = m.y;
            v.z = m.z;
            if (!(v.z < 0.0f))
                return;
            s = 1.0f / -v.z;
            Mat4_TransformPoint((float *)&v, (const float *)&v, (const float *)EffectCamera_GetProjection((Mat4 *)&a));
            Vfpu_Vec3Scale(&v, &v, s);
            x = (v.x * 0.5f + 0.5f) * 480.0f;
            y = (v.y * -0.5f + 0.5f) * 272.0f;
            z = (v.z + 1.0f) * 16777215.0f;
        } else {
            x = node->x;
            y = node->y;
            z = node->z;
        }
    }
    {
        {
            int r = particle->red, g = particle->green, b = particle->blue, a = particle->alpha;
            float v = particle->scale.x, u = particle->scale.y;
            d.r = r;
            d.g = g;
            d.b = b;
            d.a = a;
            d.x = x;
            d.y = y;
            d.z = z;
            d.v = v;
            d.u = u;
        }
        EffectScreen_DrawKind9(&d);
    }
}

typedef struct O O;

void Particle_DrawScreen(void *o, Emitter *emitter, int a)
{
    switch (emitter->kind) {
    case 4:
        Particle_DrawBurst((Particle *)((O *)o), emitter, a);
        break;
    case 6:
        Particle_DrawKind6((Particle *)((O *)o), emitter, a);
        break;
    case 8:
        Particle_DrawBlur((Particle *)((O *)o), emitter, a);
        break;
    case 9:
        Particle_DrawKind9((Particle *)((O *)o), emitter, a);
        break;
    }
}

typedef struct UpdateMoveView {
    char p0[0x9C];
    Vec3 pos;
    Vec3 previousPosition;
    Vec3 velocity;
    char pC0[0x118 - 0xC0];
    float speed;
    char p11C[0x170 - 0x11C];
    char forceAnim[0x14];
    float forceStrength;
    char p188[0x1AC - 0x188];
    float time;
    char p1B0[8];
    float fallSpeed;
    char p1BC[0x23C - 0x1BC];
    signed char state, flags;
} UpdateMoveView;

static __inline int Flip(Emitter *emitter)
{
    return ((unsigned)(emitter->flags & 0x10)) >> 4;
}

void Particle_UpdateMove(void *o, Emitter *emitter)
{
    Vec3 v;
    Vec3 d;
    float dt = EffectTime_GetParticleStep();
    int flip = Flip(emitter);
    if (((UpdateMoveView *)o)->flags & 4) {
        ((UpdateMoveView *)o)->state &= ~0x40;
        return;
    }
    {
        float s, r, k;
        ((UpdateMoveView *)o)->previousPosition = ((UpdateMoveView *)o)->pos;
        r = ((UpdateMoveView *)o)->forceStrength;
        s = ((UpdateMoveView *)o)->speed;
        int c = KeyAnim_IsFlag4((KeyAnim *)(((UpdateMoveView *)o)->forceAnim));
        int f = ((UpdateMoveView *)o)->state;
        if (!c)
            r = dt * r;
        k = emitter->gravity;
        if (dt != 1.0f)
            s = dt * s;
        if (f & 0x20)
            v = ((UpdateMoveView *)o)->velocity;
        else if (s != 0.0f)
            Vfpu_Vec3Scale(&v, &((UpdateMoveView *)o)->velocity, s);
        else
            sceVfpuMemset((unsigned char *)&v, 0, sizeof(Vec3));
        if (r != 0.0f) {
            switch (ForceKeys_GetKind((char *)emitter->forceKeys)) {
            case 0:
                Particle_GetForceWorld((int)((UpdateMoveView *)o), &d, r);
                break;
            case 1:
                Particle_GetForceLocal((Particle *)((UpdateMoveView *)o), &d, r);
                break;
            case 2:
                Particle_GetForceRotated((Particle *)((UpdateMoveView *)o), &d, r);
                break;
            }
            if (flip)
                d.y = -d.y;
            Vfpu_Vec3Add(&v, &v, &d);
        }
        if (k != 0.0f) {
            float de = EffectTime_GetParticleStep();
            float ca = ((UpdateMoveView *)o)->time;
            int fl = ((UpdateMoveView *)o)->state;
            float bb = ca + de;
            float y = v.y;
            if (bb != ca)
                ((UpdateMoveView *)o)->fallSpeed = func_08994908(((UpdateMoveView *)o)->fallSpeed, k * fabs(bb - ca));
            if (!(fl & 0x80))
                v.y = y + ((UpdateMoveView *)o)->fallSpeed * dt;
            else
                v.y = y - dt * k;
        }
        if (s != 0.0f || r != 0.0f || k != 0.0f)
            Vfpu_Vec3Add(&((UpdateMoveView *)o)->pos, &((UpdateMoveView *)o)->pos, &v);
    }
}

static inline void Align(Mat44A *a, const Vec4A *ref, const Vec4A *d, Vec4A *ax, float *flip)
{
    float dot = Vfpu_Vec3Dot(ref, d);
    if (dot >= 0.999999f) {
        Vfpu_Mat4Identity(a);
        return;
    }
    if (dot <= -0.999999f) {
        Vfpu_Mat4Identity(a);
        *flip = -1.0f;
        return;
    }
    Vfpu_Vec3Cross(ax, ref, d);
    if (!(ax->x == 0.0f && ax->y == 0.0f && ax->z == 0.0f))
        Mat4_FromAxisAngle((Mat4 *)a, a, (Vec4 *)ax, sceVfpuScalarAcos(dot));
}

static inline void Rot3(Particle *particle, float x, float y, float z)
{
    if (x != 0.0f && y == 0.0f && z == 0.0f)
        sceVfpuMatrix4RotX(((Mat44A *)&particle->matrix), ((Mat44A *)&particle->matrix), x);
    else if (x == 0.0f && y != 0.0f && z == 0.0f)
        sceVfpuMatrix4RotY(((Mat44A *)&particle->matrix), ((Mat44A *)&particle->matrix), y);
    else if (x == 0.0f && y == 0.0f && z != 0.0f)
        sceVfpuMatrix4RotZ(((Mat44A *)&particle->matrix), ((Mat44A *)&particle->matrix), z);
    else
        Mat4_RotateYXZ((Mat4 *)((Mat44A *)&particle->matrix), (Mat4 *)((Mat44A *)&particle->matrix), x, y, z);
}

static inline void Sw(Particle *particle, Mat44A *pc, Mat44A *pd, int mode)
{
    switch (mode) {
    case 0:
    case 1:
        if (KeyAnim_IsFlag4((KeyAnim *)particle->offsetAnim))
            Mat4_RotateYXZ((Mat4 *)((Mat44A *)&particle->matrix), (Mat4 *)((Mat44A *)&particle->matrix),
                particle->rotation.x, particle->rotation.y, particle->rotation.z);
        else
            sceVfpuMatrix4RotZ(((Mat44A *)&particle->matrix), ((Mat44A *)&particle->matrix), particle->rotation.z);
        break;
    case 2:
    case 3:
        if (KeyAnim_IsFlag4((KeyAnim *)particle->offsetAnim))
            Mat4_RotateYXZ((Mat4 *)((Mat44A *)&particle->matrix), (Mat4 *)((Mat44A *)&particle->matrix),
                particle->rotation.x, particle->rotation.y, particle->rotation.z);
        else {
            sceVfpuMatrix4RotX(pc, pc, particle->rotation.x);
            sceVfpuMatrix4RotZ(pd, pd, particle->rotation.z);
            Vfpu_Mat4Mul(((Mat44A *)&particle->matrix), pc, pd);
        }
        break;
    case 4:
    case 5:
    case 6:
        Rot3(particle, particle->rotation.x, particle->rotation.y, particle->rotation.z);
        break;
    }
}

static inline void Rot(Particle *particle, int mode)
{
    Mat44A c, d;
    Vfpu_Mat4Identity(&c);
    Vfpu_Mat4Identity(&d);
    Vfpu_Mat4Identity(((Mat44A *)&particle->matrix));
    int k = mode;
    Sw(particle, &c, &d, k);
}

void Particle_UpdateRotation(Particle *particle, int mode, int arg2)
{
    if (particle->flags & 0x20)
        return;
    if (mode == 7) {
        Vec4A d, ax;
        Mat44A a, b;
        d.x = 0.0f;
        d.y = 0.0f;
        d.z = 0.0f;
        ax.x = 0.0f;
        ax.y = 0.0f;
        ax.z = 0.0f;
        ax.w = 1.0f;
        Vfpu_Mat4Identity(&a);
        Vfpu_Mat4Identity(&b);
        Vfpu_Mat4Identity(((Mat44A *)&particle->matrix));
        Vfpu_Vec3Sub(&d, ((float *)&particle->position), ((float *)&particle->previousPosition));
        Vfpu_Vec3Normalize(&d, &d);
        if (particle->state & 4) {
            Align(&a, &D_08A1F7BC, &d, &ax, &a.m[2][2]);
        } else {
            Align(&a, &D_08A1F7B0, &d, &ax, &a.m[1][1]);
        }
        Mat4_RotateYXZ((Mat4 *)&b, (Mat4 *)&b, particle->rotation.x, particle->rotation.y, particle->rotation.z);
        Vfpu_Mat4Mul(((Mat44A *)&particle->matrix), &a, &b);
    } else {
        Rot(particle, mode);
    }
}

typedef struct Q {
    char p0[0x9C];
    float x, y, z, ox, oy, oz;
    char pB4[0xC0 - 0xB4];
    char textureAnim[0xC];
    char sCC[0x10];
    char sDC[0x10];
    char scaleAnim[0x20];
    char speedAnim[0x10];
    char rotationAnim[0x24];
    char colorAnim[0x23];
    unsigned char alpha;
    char p164[0xC];
    char forceAnim[0x20];
    char offsetAnim[0x14];
    int model;
    char p1A8[4];
    float time, timeScale, life;
    char p1B8[0x23C - 0x1B8];
    signed char state;
    char p23D[5];
    short parent;
} Q;

static __inline void Disp(Q *q, Emitter *emitter, int kind)
{
    switch (kind) {
    case 2:
        Particle_UpdateModelSpeed((Particle *)q, emitter);
        break;
    case 3:
        Particle_AddLight((Particle *)q, emitter);
        break;
    case 4:
        Particle_UpdateSpin((Particle *)q, emitter);
        break;
    case 5:
        Particle_MarkTrailDirty((Particle *)q, emitter);
        break;
    case 7:
        Particle_BuildFlare(q, emitter);
        break;
    case 8:
        Particle_UpdateBlur(q, emitter);
        break;
    }
}

static __inline void Disp2(Q *q, Emitter *emitter, int *kind)
{
    switch (*kind) {
    case 2:
        Particle_UpdateModelSpeed((Particle *)q, emitter);
        break;
    case 3:
        Particle_AddLight((Particle *)q, emitter);
        break;
    case 4:
        Particle_UpdateSpin((Particle *)q, emitter);
        break;
    case 5:
        Particle_MarkTrailDirty((Particle *)q, emitter);
        break;
    case 7:
        Particle_BuildFlare(q, emitter);
        break;
    case 8:
        Particle_UpdateBlur(q, emitter);
        break;
    }
}

static __inline void Disp3(Q *q, Emitter *emitter, short kind)
{
    switch (kind) {
    case 2:
        Particle_UpdateModelSpeed((Particle *)q, emitter);
        break;
    case 3:
        Particle_AddLight((Particle *)q, emitter);
        break;
    case 4:
        Particle_UpdateSpin((Particle *)q, emitter);
        break;
    case 5:
        Particle_MarkTrailDirty((Particle *)q, emitter);
        break;
    case 7:
        Particle_BuildFlare(q, emitter);
        break;
    case 8:
        Particle_UpdateBlur(q, emitter);
        break;
    }
}

static __inline void Disp4(Q *q, Emitter *emitter, int kind)
{
    switch (kind - 2) {
    case 0:
        Particle_UpdateModelSpeed((Particle *)q, emitter);
        break;
    case 1:
        Particle_AddLight((Particle *)q, emitter);
        break;
    case 2:
        Particle_UpdateSpin((Particle *)q, emitter);
        break;
    case 3:
        Particle_MarkTrailDirty((Particle *)q, emitter);
        break;
    case 5:
        Particle_BuildFlare(q, emitter);
        break;
    case 6:
        Particle_UpdateBlur(q, emitter);
        break;
    }
}

void Particle_Update(void *q, Emitter *emitter)
{
    int kind;
    if (!(((Q *)q)->state & 2)) {
        Particle *particle = (Particle *)ParticlePool_Get(((Q *)q)->parent);
        if (particle && particle->node < 0)
            ((Q *)q)->parent = -1;
        kind = emitter->kind;
        EffectTime_SetParticleStep(EffectTime_GetStep() * ((Q *)q)->timeScale);
        if (EffectTime_GetTag() && KeyAnim_IsConstant((KeyAnim *)(((Q *)q)->colorAnim)) && !((Q *)q)->alpha)
            ((Q *)q)->state &= ~1;
        if (emitter->flags2 & 6 && PositionKeys_GetAttachKind((char *)emitter->positionKeys) == 6) {
            void *p = (void *)EmitterPool_Get(emitter->parentEmitter);
            if (!p || !Emitter_HasParticle((int)p, ((Q *)q)->parent)) {
                ((Q *)q)->state &= ~1;
                ((Q *)q)->life = 0.0f;
            }
        }
        if (!(((Q *)q)->state & 1)) {
            ((Q *)q)->life -= EffectTime_GetParticleStep();
            if (((Q *)q)->life < 0.0f && ((Q *)q)->time != 0.0f) {
                if (kind == 5 && ((Q *)q)->alpha && !Trail_IsDone((Trail *)(((Q *)q)->model))) {
                    Trail_DropOldest((Trail *)(((Q *)q)->model), 1.0f);
                    goto end;
                }
                ((Q *)q)->state |= 2;
                goto end;
            }
        }
        if (KeyAnim_IsActive((KeyAnim *)(((Q *)q)->textureAnim)))
            TextureAnim_Update((TextureKeyAnim *)(((Q *)q)->textureAnim), (int)((char *)emitter->textureKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Q *)q)->sCC)))
            UvAnim_Update(((Q *)q)->sCC, (int)((char *)emitter->uvKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Q *)q)->sDC)))
            UvAnim_Update(((Q *)q)->sDC, (int)((char *)emitter->uvKeys2));
        if (KeyAnim_IsActive((KeyAnim *)(((Q *)q)->scaleAnim)))
            ScaleAnim_Update((ScaleKeyAnim *)(((Q *)q)->scaleAnim), (int)((char *)emitter->scaleKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Q *)q)->speedAnim)))
            SpeedAnim_Update((SpeedKeyAnim *)(((Q *)q)->speedAnim), (int)((char *)emitter->speedKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Q *)q)->rotationAnim)))
            RotAnim_Update((RotKeyAnim *)(((Q *)q)->rotationAnim), (int)((char *)emitter->rotationKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Q *)q)->colorAnim)))
            ColorAnim_Update(((Q *)q)->colorAnim, (int)((char *)emitter->colorKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Q *)q)->forceAnim)) || KeyAnim_IsFlag4((KeyAnim *)(((Q *)q)->forceAnim)))
            ForceAnim_Update((ForceKeyAnim *)(((Q *)q)->forceAnim), (char *)emitter->forceKeys);
        if (KeyAnim_IsActive((KeyAnim *)(((Q *)q)->offsetAnim)))
            OffsetAnim_Update(((Q *)q)->offsetAnim, (int)((char *)emitter->offsetKeys));
        Particle_UpdateMove((Q *)q, emitter);
        {
            int k = kind;
            Disp((Q *)q, emitter, k);
        }
        int n = 4;
        int k, m;
        if (emitter->kind != 1)
            n = RotationKeys_GetMode((char *)emitter->rotationKeys);
        k = n;
        m = func_08956138((char *)emitter->rotationKeys);
        if (((Q *)q)->time == 0.0f) {
            Particle_UpdateRotation((Particle *)((Q *)q), k, m);
        } else if (n == 7) {
            if (((Q *)q)->x != ((Q *)q)->ox || ((Q *)q)->y != ((Q *)q)->oy || ((Q *)q)->z != ((Q *)q)->oz)
                Particle_UpdateRotation((Particle *)((Q *)q), k, m);
        } else if (KeyAnim_IsActive((KeyAnim *)(((Q *)q)->rotationAnim))) {
            Particle_UpdateRotation((Particle *)((Q *)q), k, m);
        }
        ((Q *)q)->time += EffectTime_GetParticleStep();
    }
end:;
}

typedef struct DrawBurstNode {
    float m[4][4];
    unsigned char c[4];
} DrawBurstNode;

static inline void Set(Vec3WA *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 0;
}

static inline void SetPos(TexColorVertex *vertex, float x, float y, float z)
{
    vertex->x = x;
    vertex->y = y;
    vertex->z = z;
}

void Particle_DrawBurst(Particle *particle, Emitter *emitter, int arg2)
{
    Mat44A m0, m1, m2, world;
    Vec3 size, pos, scr, half;
    Vec3WA at, eye, up;
    DrawBurstNode *node;
    TexColorVertex *vertex, *q;
    unsigned char *c;
    float lim, rx, ry, a, b, d, ang;
    int i, iw, ih, blend;
    Mat44A *view = &m2, *look = &m1;
    int one = 1, two = 2;
    float scale = 1.0f;
    int cnt = 10;
    unsigned int cc;
    float P134, P138, P13C;
    size = particle->scale;
    lim = size.z;
    a = particle->textureTime;
    b = particle->distortU;
    d = particle->distortV;
    P134 = particle->rotation.x;
    P138 = particle->rotation.y;
    P13C = particle->rotation.z;
    if (P134 > 0.0f)
        a = P134 * 57.29578f;
    if (P138 > 0.0f)
        b = P138 * 57.29578f;
    if (P13C > 0.0f)
        d = P13C * 57.29578f;
    node = (DrawBurstNode *)ParticlePool_GetMatrix(particle->node);
    c = node->c;
    if (!(emitter->flags & 0x10)) {
        Vfpu_Mat4Identity(&m2);
        Vfpu_Mat4Identity(&m1);
        Vfpu_Mat4Identity(&m0);
        m2.m[3][0] = node->m[3][0];
        m2.m[3][1] = node->m[3][1];
        m2.m[3][2] = node->m[3][2];
        Vfpu_Mat4Mul(&m2, EffectCamera_GetView(&m1), &m2);
        pos.x = m2.m[3][0];
        pos.y = m2.m[3][1];
        pos.z = m2.m[3][2];
        if (pos.z < 0.0f)
            scale = 1.0f / -pos.z;
        half.x = size.x * 0.5f;
        half.y = size.y * 0.5f;
        half.z = 0.0f;
        Mat4_TransformPoint((float *)&pos, (const float *)&pos, (const float *)EffectCamera_GetProjection((Mat4 *)&m0));
        Vfpu_Vec3Scale(&pos, &pos, scale);
        scr.x = (pos.x * 0.5f + 0.5f) * 480.0f;
        scr.y = (pos.y * -0.5f + 0.5f) * 272.0f;
        scr.z = (pos.z + 1.0f) * 16777215.0f;
        Mat4_TransformPoint(
            (float *)&size, (const float *)&half, (const float *)EffectCamera_GetProjection((Mat4 *)&m0));
        Vfpu_Vec3Scale(&size, &size, scale);
        half.x = size.x * 480.0f;
        half.y = size.y * 272.0f;
    } else {
        scr.x = node->m[3][0];
        scr.y = node->m[3][1];
        scr.z = node->m[3][2];
        half.x = size.x;
        half.y = size.y;
        half.z = 0.0f;
        size.x = size.x / 480.0f;
        size.y = size.y / 272.0f;
    }
    iw = (int)(half.x * 0.5f);
    ih = (int)(half.y * 0.5f);
    rx = size.x * lim;
    ry = size.y * lim;
    float iu = 1.0f / 480.0f, iv = 1.0f / 272.0f;
    if (rx > lim)
        rx = lim;
    if (ry > lim)
        ry = lim;
    ang = 0.0f;
    vertex = (TexColorVertex *)sceGuGetMemory(0xF0);
    i = 0;
    q = vertex;
    for (i = 0, q = vertex; i < cnt; i++, q++) {
        if (i == 0) {
            q->x = scr.x;
            q->y = scr.y;
            q->z = 0.0f;
            q->u = q->x * iu;
            q->v = q->y * iv;
            q->u += Vfpu_Sinf(Math_DegToRad(a)) * rx * b;
            q->v += Vfpu_Cosf(Math_DegToRad(a)) * ry * d;
            cc = c[1] << 8 | c[0];
            cc |= c[3] << 24;
            cc |= c[2] << 16;
            q->color = cc;
            q->u *= 0.9375f;
            q->v *= 0.53125f;
        } else if (i == cnt - 1) {
            q->x = vertex[1].x;
            q->y = vertex[1].y;
            q->z = 0.0f;
            q->u = vertex[1].u;
            q->v = vertex[1].v;
            q->color = vertex[1].color;
        } else {
            float s, k;
            s = Vfpu_Sinf(Math_DegToRad(ang));
            k = Vfpu_Cosf(Math_DegToRad(ang));
            ang += 45.0f;
            SetPos(q, scr.x + s * iw, scr.y + k * ih, 0.0f);
            q->u = q->x * iu;
            q->v = q->y * iv;
            q->color = c[2] << 16 | c[1] << 8 | c[0];
            q->u *= 0.9375f;
            q->v *= 0.53125f;
        }
    }
    Set(&at, 0.0f, 0.0f, 0.0f);
    Set(&eye, 0.0f, 0.0f, 1.0f);
    Set(&up, 0.0f, 1.0f, 0.0f);
    Vfpu_Mat4Identity(&m2);
    sceVfpuOrthoMatrix(&m2, 0.0f, 480.0f, 272.0f, 0.0f, 0.01f, 3000.0f);
    sceGuSetMatrix(0, &m2);
    Vfpu_Mat4Identity(&m1);
    Vfpu_Mat4LookAt(&m1, &eye, &at, &up);
    sceGuSetMatrix(1, &m1);
    Vfpu_Mat4Identity(&world);
    sceGuSetMatrix(2, &world);
    blend = ColorKeys_GetBlend(emitter->colorKeys);
    if (blend == 0)
        sceGuBlendFunc(0, 2, 3, 0, 0);
    else if (blend == one)
        sceGuBlendFunc(0, 2, 10, 0, -1);
    else if (blend == two)
        sceGuBlendFunc(2, 2, 10, 0, -1);
    else if (blend == 3)
        sceGuBlendFunc(0, 2, 1, 0, 0);
    sceGuEnable(4);
    sceGuTexOffset(0.0f, 0.0f);
    sceGuTexWrap(0, 0);
    sceGuEnable(9);
    sceGuDrawArray(5, (void *)0x19F, cnt, 0, vertex);
}

void Particle_UpdateBlurStub(int arg0)
{
}

int Particle_InitModelStub(int arg0, int arg1)
{
    return -1;
}
