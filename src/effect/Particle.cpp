#include "game/particle.h"
#include "game/bone_funcs.h"
#include "game/color_anim_funcs.h"
#include "game/color_keys_funcs.h"
#include "game/effect.h"
#include "game/effect_camera_funcs.h"
#include "game/effect_context_funcs.h"
#include "game/effect_funcs.h"
#include "game/effect_globals.h"
#include "game/effect_model.h"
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
#include "game/model.h"
#include "game/model_funcs.h"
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
extern Vec4 g_ParticleQuadCorners[4];
double func_08994908(double, double);
extern Vec4A D_08A1F7BC;
extern Vec4A D_08A1F7B0;
int func_08956138(char *);
}

void Particle_GetForceWorld(int particle, Vec3 *out, float scale)
{
    Vfpu_Vec3Scale(out, &((Particle *)particle)->force, scale);
}

void Particle_GetForceLocal(Particle *particle, Vec3 *out, float scale)
{
    float matrix[16];
    struct Vec3 dir;
    Vfpu_QuatToMat4((Mat4 *)matrix, &particle->quaternion);
    Mat4_TransformDir((float *)&dir, (const float *)&particle->force, matrix);
    Vfpu_Vec3Scale(out, &dir, scale);
}

void Particle_GetForceRotated(Particle *particle, Vec3 *out, float scale)
{
    float matrix[16], rotMatrix[16];
    struct Vec3 dir;
    Vfpu_QuatToMat4((Mat4 *)matrix, &particle->quaternion);
    sceVfpuMatrix4RotZ(rotMatrix, rotMatrix, particle->forceAngle);
    Vfpu_Mat4Mul(matrix, matrix, rotMatrix);
    Mat4_TransformDir((float *)&dir, (const float *)&particle->force, matrix);
    Vfpu_Vec3Scale(out, &dir, scale);
}

void Particle_CheckVisibleStub(Particle *particle, unsigned char *arg1, float arg2, float arg3, float arg4)
{
}

int Particle_CheckVisibleModel(Particle *particle, Emitter *emitter, Mat4 *matrix)
{
    if ((emitter->flags & 0x40) || (emitter->flags & 0x80)) {
        unsigned char *color = (unsigned char *)ParticlePool_GetColor(particle->node);
        Mat4 worldView, view;
        Vfpu_Mat4Mul(&worldView, EffectCamera_GetView(&view), matrix);
        Emitter_ApplyDepthFade(emitter, worldView.m[14], &color[3]);
        if (color[3] == 0) {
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

int Particle_CheckVisibleScreen(Particle *particle, Emitter *emitter, ParticleView *matrix)
{
    if (emitter->flags2 & 1)
        Particle_CheckVisibleStub(particle, (unsigned char *)ParticlePool_GetColor(particle->node), matrix->pos.x,
            matrix->pos.y, matrix->pos.z);
    if (PositionKeys_GetAttachKind(((char *)emitter->positionKeys)) == 0xC) {
        Vec3 projected, pos;
        float x = matrix->pos.x, y = matrix->pos.y, z = matrix->pos.z;
        Vfpu_Vec3Set(&pos, x, y, z);
        EffectCamera_ProjectPoint(&projected, &pos);
        matrix->pos.x = projected.x;
        matrix->pos.y = projected.y;
        matrix->pos.z = projected.z;
    }
    return 1;
}

int Particle_GetDepth(int particle, Emitter *emitter, int *matrixArg, float *depth)
{
    Mat4 *matrix = (Mat4 *)matrixArg;
    Vec4 pos;
    Mat4 view;
    EffectCamera_GetView(&view);
    Vfpu_Vec3Set(&pos, matrix->m[12], matrix->m[13], matrix->m[14]);
    Mat4_TransformPoint((float *)&pos, (const float *)&pos, (const float *)&view);
    if (depth != 0)
        *depth = pos.z;
    return 1;
}

void Particle_DrawQuad(Particle *particle, Emitter *emitter, void *pack)
{
    unsigned int texCount = 0;
    int m = 0;
    int matrix;
    if (particle->texture >= 0) {
        EffectPack_BindTexture((EffectPack *)pack, particle->texture, 0, emitter->textureWrap);
        texCount = 1;
    }
    if (particle->previousTexture >= 0) {
        if (texCount == 0)
            m = 1;
        texCount = (texCount + 1) & 0xFF;
    }
    EffectRender_SetDepthTest(particle, KeyAnim_IsFlag4((KeyAnim *)particle->textureAnim));
    if (g_EffectTexCount != texCount)
        g_EffectTexCount = texCount;
    if (D_08AF08B0 != m)
        D_08AF08B0 = m;
    matrix = ParticlePool_GetMatrix(particle->node);
    Particle_DrawShape(particle, texCount, particle->node & 0xFFFF, (void *)matrix);
}

void Particle_DrawPoint(Particle *particle, int emitter, int pack)
{
    short texture;
    unsigned int texCount;
    EffectContext_GetEffect();
    texture = particle->texture;
    texCount = 0;
    if (texture >= 0) {
        EffectPack_BindTexture((EffectPack *)pack, (int)texture, 0, ((Emitter *)emitter)->textureWrap);
        texCount = 1;
    }
    if (particle->previousTexture >= 0) {
        texCount = (texCount + 1) & 0xFF;
    }
    EffectRender_SetDepthTest(particle, KeyAnim_IsFlag4((KeyAnim *)particle->textureAnim));
    if (g_EffectTexCount != texCount) {
        g_EffectTexCount = texCount;
    }
    Particle_DrawPointShape((int)particle, (int)texCount, particle->node & 0xFFFF);
}

void Particle_DrawModel(Particle *particle, Emitter *emitter, int arg2)
{
    ParticlePool_GetMatrix(particle->node);
    if (!particle->model) {
        return;
    }
    EffectModel_Draw((EffectModel *)particle->model);
}

void Particle_DrawPointShape(int particle, int mode, unsigned short node)
{
    ParticleNode *matrix = (ParticleNode *)ParticlePool_GetMatrixOrNull((short)node);
    switch (mode) {
    case 0: {
        void *vertex = sceGuGetMemory(0xC);
        Vfpu_Vec3Set(vertex, matrix->matrix.m[12], matrix->matrix.m[13], matrix->matrix.m[14]);
        sceGuDrawArray(0, (void *)0x180, 1, 0, vertex);
    } break;
    case 1: {
        void *vertex = sceGuGetMemory(0xC);
        Vfpu_Vec3Set(vertex, matrix->matrix.m[12], matrix->matrix.m[13], matrix->matrix.m[14]);
        sceGuDrawArray(0, (void *)0x180, 1, 0, vertex);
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

void Particle_InitTrail(int particle, void *arg1)
{
    unsigned int trail;
    int maxPoints;
    unsigned char pos[12];
    maxPoints = 0x1E;
    ((Particle *)particle)->state |= 8;
    sceVfpuMemcpy((unsigned int *)pos, (const unsigned int *)&((Particle *)particle)->velocity, 0xC);
    trail = (unsigned int)Trail_New(maxPoints, (const Vec3 *)pos);
    ((Particle *)particle)->model = (void *)trail;
}

void Particle_UpdateSpin(Particle *particle, Emitter *emitter)
{
    particle->textureTime += particle->textureStep;
    if (particle->textureTime < -360.0f)
        particle->textureTime += 360.0f;
    if (!(particle->textureTime <= 360.0f))
        particle->textureTime -= 360.0f;
}

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

void Particle_AddLight(Particle *particle, Emitter *emitter)
{
    Vec3 position, color;
    float scale = particle->scale.x;
    if (particle->scale.x != 0.0f) {
        int r = particle->red * particle->lightRed;
        int g = particle->green * particle->lightGreen;
        int b = particle->blue * particle->lightBlue;
        {
            int r1 = MIN(MAX(r, 0), 255);
            int g1 = MIN(MAX(g, 0), 255);
            int b1 = MIN(MAX(b, 0), 255);
            color.x = r1 * (1.0f / 255.0f);
            color.y = g1 * (1.0f / 255.0f);
            color.z = b1 * (1.0f / 255.0f);
        }
        {
            float radiusSquared = particle->scale.x * particle->scale.x;
            Particle_GetWorldPos(particle, &position);
            Effect_AddLight((Effect *)EffectContext_GetEffect(), &position, &color, radiusSquared);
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

void Particle_Clear(Particle *particle)
{
    sceVfpuMemset((unsigned char *)particle, 0, sizeof(Particle));
    Vfpu_Mat4Identity(&particle->matrix);
    Vfpu_Mat4Identity(&particle->attachMatrix);
    particle->model = 0;
    particle->motionId = 0;
    particle->stateFlags = 0;
    particle->node = -1;
    particle->next = -1;
    particle->parent = -1;
}

void Particle_Draw(Particle *particle, Emitter *emitter, int pack)
{
    if (particle->flags & 8) {
        switch (emitter->kind) {
        case 0:
            Particle_DrawQuad(particle, emitter, (void *)pack);
            break;
        case 1:
            Particle_DrawPoint(particle, (int)emitter, pack);
            break;
        case 2:
            Particle_DrawModel(particle, emitter, pack);
            break;
        case 5:
            Particle_DrawTrail(particle, emitter, (void *)pack);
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

void Particle_BuildQuad(Particle *particle, Emitter *emitter, unsigned int vertexIndex)
{
    Vec4 corners[4];
    ParticleNode *node;
    unsigned int i = 0;
    memcpy(corners, g_ParticleQuadCorners, sizeof(corners));
    node = (ParticleNode *)ParticlePool_GetMatrix(particle->node);
    for (; i < 4; i++) {
        Vfpu_Mat4TransformVec4(&corners[i], &node->matrix, &corners[i]);
        ((TexColorVertex *)emitter->quads)[vertexIndex + i].x = corners[i].x;
        ((TexColorVertex *)emitter->quads)[vertexIndex + i].y = corners[i].y;
        ((TexColorVertex *)emitter->quads)[vertexIndex + i].z = corners[i].z;
        ((TexColorVertex *)emitter->quads)[vertexIndex + i].color =
            (node->color[1] << 8 | node->color[0]) | (node->color[3] << 24 | node->color[2] << 16);
    }
    ((TexColorVertex *)emitter->quads)[vertexIndex].u = 0.0f;
    ((TexColorVertex *)emitter->quads)[vertexIndex].v = 0.0f;
    ((TexColorVertex *)emitter->quads)[vertexIndex + 1].u = 0.0f;
    ((TexColorVertex *)emitter->quads)[vertexIndex + 1].v = 1.0f;
    ((TexColorVertex *)emitter->quads)[vertexIndex + 2].u = 1.0f;
    ((TexColorVertex *)emitter->quads)[vertexIndex + 2].v = 0.0f;
    ((TexColorVertex *)emitter->quads)[vertexIndex + 3].u = 1.0f;
    ((TexColorVertex *)emitter->quads)[vertexIndex + 3].v = 1.0f;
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
    void *scaleKeys = emitter->scaleKeys;
    if (scaleKeys) {
        sx = ScaleKeys_GetRandomX(scaleKeys);
        sy = ScaleKeys_GetRandomY((char *)scaleKeys);
    }
    float u0 = emitter->position.position.x;
    float u1 = emitter->position.position.y;
    ZoomBlur zoomBlur;
    zoomBlur.count = id;
    zoomBlur.alphaStart = x0;
    zoomBlur.alphaEnd = x1;
    zoomBlur.red = c0;
    zoomBlur.green = c1;
    zoomBlur.blue = c2;
    zoomBlur.alpha = c3;
    zoomBlur.startScaleX = px;
    zoomBlur.startScaleY = py;
    zoomBlur.textureScale = pz;
    zoomBlur.scaleX = sx;
    zoomBlur.scaleY = sy;
    zoomBlur.offsetX = u0;
    zoomBlur.offsetY = u1;
    EffectScreen_DrawZoomBlur(&zoomBlur);
}

typedef struct EffectKind9Arg {
    int r, g, b, a;
    float x, y, z, u, v;
} EffectKind9Arg;

void Particle_DrawKind9(Particle *particle, Emitter *emitter, int arg2)
{
    EffectKind9Arg arg;
    float x = 0.0f, y = x, z = y;
    if (particle && emitter) {
        ParticleNode *node = (ParticleNode *)ParticlePool_GetMatrix(particle->node);
        if (!(emitter->flags & 0x10)) {
            Mat44A a, m, b;
            Vec3 pos;
            float invNegZ;
            Vfpu_Mat4Identity(&m);
            m.m[3][0] = node->matrix.m[12];
            m.m[3][1] = node->matrix.m[13];
            m.m[3][2] = node->matrix.m[14];
            Vfpu_Mat4Mul(&m, EffectCamera_GetView(&b), &m);
            pos.x = m.m[3][0];
            pos.y = m.m[3][1];
            pos.z = m.m[3][2];
            if (!(pos.z < 0.0f))
                return;
            invNegZ = 1.0f / -pos.z;
            Mat4_TransformPoint(
                (float *)&pos, (const float *)&pos, (const float *)EffectCamera_GetProjection((Mat4 *)&a));
            Vfpu_Vec3Scale(&pos, &pos, invNegZ);
            x = (pos.x * 0.5f + 0.5f) * 480.0f;
            y = (pos.y * -0.5f + 0.5f) * 272.0f;
            z = (pos.z + 1.0f) * 16777215.0f;
        } else {
            x = node->matrix.m[12];
            y = node->matrix.m[13];
            z = node->matrix.m[14];
        }
    }
    {
        {
            int r = particle->red, g = particle->green, b = particle->blue, a = particle->alpha;
            float pos = particle->scale.x, u = particle->scale.y;
            arg.r = r;
            arg.g = g;
            arg.b = b;
            arg.a = a;
            arg.x = x;
            arg.y = y;
            arg.z = z;
            arg.v = pos;
            arg.u = u;
        }
        EffectScreen_DrawKind9(&arg);
    }
}

void Particle_DrawScreen(void *particle, Emitter *emitter, int pack)
{
    switch (emitter->kind) {
    case 4:
        Particle_DrawBurst((Particle *)particle, emitter, pack);
        break;
    case 6:
        Particle_DrawKind6((Particle *)particle, emitter, pack);
        break;
    case 8:
        Particle_DrawBlur((Particle *)particle, emitter, pack);
        break;
    case 9:
        Particle_DrawKind9((Particle *)particle, emitter, pack);
        break;
    }
}

static __inline int Flip(Emitter *emitter)
{
    return ((unsigned)(emitter->flags & 0x10)) >> 4;
}

void Particle_UpdateMove(void *particle, Emitter *emitter)
{
    Vec3 move;
    Vec3 force;
    float dt = EffectTime_GetParticleStep();
    int flip = Flip(emitter);
    if (((Particle *)particle)->flags & 4) {
        ((Particle *)particle)->state &= ~0x40;
        return;
    }
    {
        float s, r, k;
        ((Particle *)particle)->previousPosition = ((Particle *)particle)->position;
        r = ((Particle *)particle)->forceStrength;
        s = ((Particle *)particle)->speed;
        int c = KeyAnim_IsFlag4((KeyAnim *)(((Particle *)particle)->forceAnim));
        int f = ((Particle *)particle)->state;
        if (!c)
            r = dt * r;
        k = emitter->gravity;
        if (dt != 1.0f)
            s = dt * s;
        if (f & 0x20)
            move = ((Particle *)particle)->velocity;
        else if (s != 0.0f)
            Vfpu_Vec3Scale(&move, &((Particle *)particle)->velocity, s);
        else
            sceVfpuMemset((unsigned char *)&move, 0, sizeof(Vec3));
        if (r != 0.0f) {
            switch (ForceKeys_GetKind((char *)emitter->forceKeys)) {
            case 0:
                Particle_GetForceWorld((int)particle, &force, r);
                break;
            case 1:
                Particle_GetForceLocal((Particle *)particle, &force, r);
                break;
            case 2:
                Particle_GetForceRotated((Particle *)particle, &force, r);
                break;
            }
            if (flip)
                force.y = -force.y;
            Vfpu_Vec3Add(&move, &move, &force);
        }
        if (k != 0.0f) {
            float de = EffectTime_GetParticleStep();
            float ca = ((Particle *)particle)->time;
            int fl = ((Particle *)particle)->state;
            float bb = ca + de;
            float y = move.y;
            if (bb != ca)
                ((Particle *)particle)->fallSpeed = func_08994908(((Particle *)particle)->fallSpeed, k * fabs(bb - ca));
            if (!(fl & 0x80))
                move.y = y + ((Particle *)particle)->fallSpeed * dt;
            else
                move.y = y - dt * k;
        }
        if (s != 0.0f || r != 0.0f || k != 0.0f)
            Vfpu_Vec3Add(&((Particle *)particle)->position, &((Particle *)particle)->position, &move);
    }
}

static inline void Align(Mat44A *matrix, const Vec4A *ref, const Vec4A *dir, Vec4A *axis, float *flip)
{
    float dot = Vfpu_Vec3Dot(ref, dir);
    if (dot >= 0.999999f) {
        Vfpu_Mat4Identity(matrix);
        return;
    }
    if (dot <= -0.999999f) {
        Vfpu_Mat4Identity(matrix);
        *flip = -1.0f;
        return;
    }
    Vfpu_Vec3Cross(axis, ref, dir);
    if (!(axis->x == 0.0f && axis->y == 0.0f && axis->z == 0.0f))
        Mat4_FromAxisAngle((Mat4 *)matrix, matrix, (Vec4 *)axis, sceVfpuScalarAcos(dot));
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

static inline void Sw(Particle *particle, Mat44A *rotX, Mat44A *rotZ, int mode)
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
            sceVfpuMatrix4RotX(rotX, rotX, particle->rotation.x);
            sceVfpuMatrix4RotZ(rotZ, rotZ, particle->rotation.z);
            Vfpu_Mat4Mul(((Mat44A *)&particle->matrix), rotX, rotZ);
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
    Mat44A rotX, rotZ;
    Vfpu_Mat4Identity(&rotX);
    Vfpu_Mat4Identity(&rotZ);
    Vfpu_Mat4Identity(((Mat44A *)&particle->matrix));
    int rotMode = mode;
    Sw(particle, &rotX, &rotZ, rotMode);
}

void Particle_UpdateRotation(Particle *particle, int mode, int arg2)
{
    if (particle->flags & 0x20)
        return;
    if (mode == 7) {
        Vec4A dir, axis;
        Mat44A a, b;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 0.0f;
        axis.w = 1.0f;
        Vfpu_Mat4Identity(&a);
        Vfpu_Mat4Identity(&b);
        Vfpu_Mat4Identity(((Mat44A *)&particle->matrix));
        Vfpu_Vec3Sub(&dir, ((float *)&particle->position), ((float *)&particle->previousPosition));
        Vfpu_Vec3Normalize(&dir, &dir);
        if (particle->state & 4) {
            Align(&a, &D_08A1F7BC, &dir, &axis, &a.m[2][2]);
        } else {
            Align(&a, &D_08A1F7B0, &dir, &axis, &a.m[1][1]);
        }
        Mat4_RotateYXZ((Mat4 *)&b, (Mat4 *)&b, particle->rotation.x, particle->rotation.y, particle->rotation.z);
        Vfpu_Mat4Mul(((Mat44A *)&particle->matrix), &a, &b);
    } else {
        Rot(particle, mode);
    }
}

static __inline void DispatchParticleUpdate(Particle *particle, Emitter *emitter, int kind)
{
    switch (kind) {
    case 2:
        Particle_UpdateModelSpeed(particle, emitter);
        break;
    case 3:
        Particle_AddLight(particle, emitter);
        break;
    case 4:
        Particle_UpdateSpin(particle, emitter);
        break;
    case 5:
        Particle_MarkTrailDirty(particle, emitter);
        break;
    case 7:
        Particle_BuildFlare(particle, emitter);
        break;
    case 8:
        Particle_UpdateBlur(particle, emitter);
        break;
    }
}

void Particle_Update(void *particle, Emitter *emitter)
{
    int kind;
    if (!(((Particle *)particle)->state & 2)) {
        Particle *parent = (Particle *)ParticlePool_Get(((Particle *)particle)->parent);
        if (parent && parent->node < 0)
            ((Particle *)particle)->parent = -1;
        kind = emitter->kind;
        EffectTime_SetParticleStep(EffectTime_GetStep() * ((Particle *)particle)->timeScale);
        if (EffectTime_GetTag() && KeyAnim_IsConstant((KeyAnim *)(((Particle *)particle)->colorAnim)) &&
            !((Particle *)particle)->alpha)
            ((Particle *)particle)->state &= ~1;
        if (emitter->flags2 & 6 && PositionKeys_GetAttachKind((char *)emitter->positionKeys) == 6) {
            void *parentEmitter = (void *)EmitterPool_Get(emitter->parentEmitter);
            if (!parentEmitter || !Emitter_HasParticle((int)parentEmitter, ((Particle *)particle)->parent)) {
                ((Particle *)particle)->state &= ~1;
                ((Particle *)particle)->life = 0.0f;
            }
        }
        if (!(((Particle *)particle)->state & 1)) {
            ((Particle *)particle)->life -= EffectTime_GetParticleStep();
            if (((Particle *)particle)->life < 0.0f && ((Particle *)particle)->time != 0.0f) {
                if (kind == 5 && ((Particle *)particle)->alpha &&
                    !Trail_IsDone((Trail *)(((Particle *)particle)->model))) {
                    Trail_DropOldest((Trail *)(((Particle *)particle)->model), 1.0f);
                    goto end;
                }
                ((Particle *)particle)->state |= 2;
                goto end;
            }
        }
        if (KeyAnim_IsActive((KeyAnim *)(((Particle *)particle)->textureAnim)))
            TextureAnim_Update(
                (TextureKeyAnim *)(((Particle *)particle)->textureAnim), (int)((char *)emitter->textureKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Particle *)particle)->uvAnim)))
            UvAnim_Update(((Particle *)particle)->uvAnim, (int)((char *)emitter->uvKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Particle *)particle)->uvAnim2)))
            UvAnim_Update(((Particle *)particle)->uvAnim2, (int)((char *)emitter->uvKeys2));
        if (KeyAnim_IsActive((KeyAnim *)(((Particle *)particle)->scaleAnim)))
            ScaleAnim_Update((ScaleKeyAnim *)(((Particle *)particle)->scaleAnim), (int)((char *)emitter->scaleKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Particle *)particle)->speedAnim)))
            SpeedAnim_Update((SpeedKeyAnim *)(((Particle *)particle)->speedAnim), (int)((char *)emitter->speedKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Particle *)particle)->rotationAnim)))
            RotAnim_Update((RotKeyAnim *)(((Particle *)particle)->rotationAnim), (int)((char *)emitter->rotationKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Particle *)particle)->colorAnim)))
            ColorAnim_Update(((Particle *)particle)->colorAnim, (int)((char *)emitter->colorKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Particle *)particle)->forceAnim)) ||
            KeyAnim_IsFlag4((KeyAnim *)(((Particle *)particle)->forceAnim)))
            ForceAnim_Update((ForceKeyAnim *)(((Particle *)particle)->forceAnim), (char *)emitter->forceKeys);
        if (KeyAnim_IsActive((KeyAnim *)(((Particle *)particle)->offsetAnim)))
            OffsetAnim_Update(((Particle *)particle)->offsetAnim, (int)((char *)emitter->offsetKeys));
        Particle_UpdateMove(particle, emitter);
        {
            int k = kind;
            DispatchParticleUpdate((Particle *)particle, emitter, k);
        }
        int n = 4;
        int k, m;
        if (emitter->kind != 1)
            n = RotationKeys_GetMode((char *)emitter->rotationKeys);
        k = n;
        m = func_08956138((char *)emitter->rotationKeys);
        if (((Particle *)particle)->time == 0.0f) {
            Particle_UpdateRotation((Particle *)particle, k, m);
        } else if (n == 7) {
            if (((Particle *)particle)->position.x != ((Particle *)particle)->previousPosition.x ||
                ((Particle *)particle)->position.y != ((Particle *)particle)->previousPosition.y ||
                ((Particle *)particle)->position.z != ((Particle *)particle)->previousPosition.z)
                Particle_UpdateRotation((Particle *)particle, k, m);
        } else if (KeyAnim_IsActive((KeyAnim *)(((Particle *)particle)->rotationAnim))) {
            Particle_UpdateRotation((Particle *)particle, k, m);
        }
        ((Particle *)particle)->time += EffectTime_GetParticleStep();
    }
end:;
}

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
    Vec3 size, pos, screenPos, half;
    Vec3WA at, eye, up;
    ParticleNode *node;
    TexColorVertex *vertex, *cur;
    unsigned char *c;
    float lim, rx, ry, a, b, d, angle;
    int i, iw, ih, blend;
    Mat44A *view = &m2, *look = &m1;
    int one = 1, two = 2;
    float scale = 1.0f;
    int vertexCount = 10;
    unsigned int color;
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
    node = (ParticleNode *)ParticlePool_GetMatrix(particle->node);
    c = node->color;
    if (!(emitter->flags & 0x10)) {
        Vfpu_Mat4Identity(&m2);
        Vfpu_Mat4Identity(&m1);
        Vfpu_Mat4Identity(&m0);
        m2.m[3][0] = node->matrix.m[12];
        m2.m[3][1] = node->matrix.m[13];
        m2.m[3][2] = node->matrix.m[14];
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
        screenPos.x = (pos.x * 0.5f + 0.5f) * 480.0f;
        screenPos.y = (pos.y * -0.5f + 0.5f) * 272.0f;
        screenPos.z = (pos.z + 1.0f) * 16777215.0f;
        Mat4_TransformPoint(
            (float *)&size, (const float *)&half, (const float *)EffectCamera_GetProjection((Mat4 *)&m0));
        Vfpu_Vec3Scale(&size, &size, scale);
        half.x = size.x * 480.0f;
        half.y = size.y * 272.0f;
    } else {
        screenPos.x = node->matrix.m[12];
        screenPos.y = node->matrix.m[13];
        screenPos.z = node->matrix.m[14];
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
    angle = 0.0f;
    vertex = (TexColorVertex *)sceGuGetMemory(0xF0);
    i = 0;
    cur = vertex;
    for (i = 0, cur = vertex; i < vertexCount; i++, cur++) {
        if (i == 0) {
            cur->x = screenPos.x;
            cur->y = screenPos.y;
            cur->z = 0.0f;
            cur->u = cur->x * iu;
            cur->v = cur->y * iv;
            cur->u += Vfpu_Sinf(Math_DegToRad(a)) * rx * b;
            cur->v += Vfpu_Cosf(Math_DegToRad(a)) * ry * d;
            color = c[1] << 8 | c[0];
            color |= c[3] << 24;
            color |= c[2] << 16;
            cur->color = color;
            cur->u *= 0.9375f;
            cur->v *= 0.53125f;
        } else if (i == vertexCount - 1) {
            cur->x = vertex[1].x;
            cur->y = vertex[1].y;
            cur->z = 0.0f;
            cur->u = vertex[1].u;
            cur->v = vertex[1].v;
            cur->color = vertex[1].color;
        } else {
            float s, k;
            s = Vfpu_Sinf(Math_DegToRad(angle));
            k = Vfpu_Cosf(Math_DegToRad(angle));
            angle += 45.0f;
            SetPos(cur, screenPos.x + s * iw, screenPos.y + k * ih, 0.0f);
            cur->u = cur->x * iu;
            cur->v = cur->y * iv;
            cur->color = c[2] << 16 | c[1] << 8 | c[0];
            cur->u *= 0.9375f;
            cur->v *= 0.53125f;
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
    sceGuDrawArray(5, (void *)0x19F, vertexCount, 0, vertex);
}

void Particle_UpdateBlurStub(int arg0)
{
}

int Particle_InitModelStub(int arg0, int arg1)
{
    return -1;
}

void Particle_GetWorldPos(Particle *particle, Vec3 *out)
{
    int hasOffset = KeyAnim_IsFlag4((KeyAnim *)particle->offsetAnim);
    short flags;
    if (hasOffset) {
        Mat4 rotMatrix;
        Mat4_RotateYXZ(&rotMatrix, &rotMatrix, particle->rotation.x, particle->rotation.y, particle->rotation.z);
        Mat4_TransformDir((float *)out, (const float *)&particle->offset, (const float *)&rotMatrix);
        Vfpu_Vec3Add(out, out, &particle->position);
    } else {
        *out = particle->position;
    }
    flags = ((Effect *)EffectContext_GetEffect())->flags;
    hasOffset = 0;
    if ((flags & 1) || (flags & 2) || (flags & 4) || (flags & 0x20))
        hasOffset = 1;
    if (hasOffset)
        Mat4_TransformPoint(
            (float *)out, (const float *)out, (const float *)&((Effect *)EffectContext_GetEffect())->world);
}

struct ParticleMtx4 {
    float m[3][4];
    float t[4];
} __attribute__((aligned(16)));

int Particle_CheckVisibleBillboard(Particle *particle, Emitter *emitter, ParticleMtx4 *matrix, float *outDepth)
{
    ParticleNode *ctx = (ParticleNode *)ParticlePool_GetMatrix(particle->node);
    struct ParticleMtx4 tmp;
    struct ParticleMtx4 viewMatrix;

    struct Vec3 pos;
    {
        float x = matrix->t[0];
        float y = matrix->t[1];
        float z = matrix->t[2];
        Vfpu_Vec3Set(&pos, x, y, z);
    }

    Vfpu_Mat4Identity(&viewMatrix);
    viewMatrix.t[0] = matrix->t[0];
    viewMatrix.t[1] = matrix->t[1];
    viewMatrix.t[2] = matrix->t[2];
    Vfpu_Mat4Mul(&viewMatrix, EffectCamera_GetView(&tmp), &viewMatrix);
    if ((emitter->flags & 0x40) || (emitter->flags & 0x80)) {
        Emitter_ApplyDepthFade(emitter, matrix->t[2], &ctx->color[3]);
        if (ctx->color[3] == 0) {
            return 0;
        }
    }
    if (EffectContext_IsOutsideView(viewMatrix.t[0], viewMatrix.t[1], viewMatrix.t[2], ctx->radius)) {
        return 0;
    }
    if (emitter->flags2 & 1) {
        float x = pos.x;
        float y = pos.y;
        float z = pos.z;
        Particle_CheckVisibleStub(particle, ctx->color, x, y, z);
    }
    if (outDepth) {
        *outDepth = matrix->t[2];
    }
    return 1;
}

void Particle_InitModel(Particle *particle, void *arg1)
{
    int pack;
    void *model;
    particle->state |= 4;
    pack = (int)(((Effect *)EffectContext_GetEffect())->pack);
    model = particle->model = (void *)EffectPack_CloneModel(pack, particle->texture);
    if (model) {
        EffectModel_ClearVisible((EffectModel *)model);
        if (particle->previousTexture >= 0)
            particle->motionId = Particle_InitModelStub(pack, particle->texture);
    }
}

void Particle_GetAttachPos(Particle *particle, Vec3 *out, Emitter *emitter, int unused, Model *model)
{
    unsigned char mode = (unsigned int)(emitter->flags2 & 6) >> 1;
    Effect *effect;
    Vec3 pos;
    int skeleton;
    int attachKind;
    if (!mode) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        return;
    }
    effect = (Effect *)EffectContext_GetEffect();
    pos = model ? particle->previousPosition : particle->position;
    attachKind = PositionKeys_GetAttachKind((char *)emitter->positionKeys);
    switch (attachKind) {
    case 6: {
        Particle *parent = (Particle *)ParticlePool_Get(particle->parent);
        if (parent) {
            ParticleNode *node = (ParticleNode *)ParticlePool_GetMatrixOrNull(parent->node);
            Vec3 tmp;
            float x = node->matrix.m[12], y = node->matrix.m[13], z = node->matrix.m[14];
            Vfpu_Vec3Set(&tmp, x, y, z);
            Vfpu_Vec3Add(&pos, &pos, &tmp);
        }
        break;
    }
    case 21:
        skeleton = effect->skeleton;
        if (skeleton) {
            if (mode == 1) {
                Vec3 tmp;
                Model_GetPosition((Model *)skeleton, &tmp);
                Vfpu_Vec3Add(&pos, &tmp, &pos);
            } else if (mode == 2) {
                Mat4A tmp;
                Model_GetRotation((char **)skeleton, &tmp);
                Mat4_TransformPoint((float *)&pos, (const float *)&pos, (const float *)&tmp);
            }
        }
        break;
    default:
        if ((unsigned)attachKind >= 0x1A && (unsigned)attachKind < 0x402) {
            skeleton = effect->skeleton;
            if (skeleton) {
                if (mode == 1) {
                    Vec3A tmp;
                    Bone_LoadPositionOrZero(&tmp, skeleton, attachKind - 0x1A);
                    Vfpu_Vec3Add(&pos, (Vec3 *)&tmp, &pos);
                } else if (mode == 2) {
                    Mat4A tmp;
                    Bone_LoadRotation(&tmp, skeleton, attachKind - 0x1A);
                    Mat4_TransformPoint((float *)&pos, (const float *)&pos, (const float *)&tmp);
                }
            }
        }
        break;
    }
    *out = pos;
}

void Particle_UpdateModelSpeed(Particle *particle, Emitter *emitter)
{
    EffectModel *model = (EffectModel *)particle->model;
    if (model) {
        int motionId = particle->motionId;
        EffectModel_SetSpeed(model, EffectTime_GetParticleStep(), motionId);
    }
}
