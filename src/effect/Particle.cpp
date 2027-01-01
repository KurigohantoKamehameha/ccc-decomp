#include "game/ref.h"
#include "game/addr.h"
#include "game/particle.h"
#include "game/bone_funcs.h"
#include "game/color.h"
#include "game/color_anim_funcs.h"
#include "game/color_keys_funcs.h"
#include "game/effect.h"
#include "game/effect_camera_funcs.h"
#include "game/effect_context_funcs.h"
#include "game/effect_funcs.h"
#include "game/effect_globals.h"
#include "game/effect_model.h"
#include "game/effect_model_funcs.h"
#include "game/effect_pack.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_render.h"
#include "game/effect_render_funcs.h"
#include "game/effect_render_globals.h"
#include "game/effect_screen_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/effect_texture.h"
#include "game/effect_texture_funcs.h"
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
#include "game/particle_spawn.h"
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
#include "game/force_inline.h"
#include "game/gu.h"

extern "C" {
extern Vec4 g_ParticleQuadCorners[4];
double func_08994908(double, double);
extern Vec4A D_08A1F7BC;
extern Vec4A D_08A1F7B0;
int func_08956138(char *);
}

void Particle_GetForceWorld(Addr particle, Vec3 *out, float scale)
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

unsigned char Particle_CheckVisibleModel(Particle *particle, Emitter *emitter, Mat4 *matrix)
{
    if ((emitter->flags & EMITTER_FADES_IN) || (emitter->flags & EMITTER_FADES_OUT)) {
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
        EffectModel_SetVisible((EffectModel *)particle->model, (unsigned int)(particle->flags & PARTICLE_VISIBLE) >> 3);
    return 1;
}

struct ParticleView {
    char p[0x30];
    Vec3 pos;
};

unsigned char Particle_CheckVisibleScreen(Particle *particle, Emitter *emitter, ParticleView *matrix)
{
    if (emitter->flags2 & EMITTER_LIT)
        Particle_CheckVisibleStub(particle, (unsigned char *)ParticlePool_GetColor(particle->node), matrix->pos.x,
            matrix->pos.y, matrix->pos.z);
    if (PositionKeys_GetAttachKind(((char *)AS_POINTER(emitter->positionKeys))) == ATTACH_PROJECTED) {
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

extern "C" {
unsigned char Particle_CheckVisiblePoint(Particle *particle, Emitter *emitter, ParticleNode *matrix, float *outDepth)
{
    Mat4 viewMatrix;
    if ((emitter->flags & EMITTER_FADES_IN) || (emitter->flags & EMITTER_FADES_OUT)) {
        unsigned char *color = (unsigned char *)ParticlePool_GetColor(particle->node);
        Vec3 viewPos;
        viewPos.x = matrix->matrix.m[12];
        viewPos.y = matrix->matrix.m[13];
        viewPos.z = matrix->matrix.m[14];
        Mat4_TransformPoint(
            (float *)&viewPos, (const float *)&viewPos, (const float *)EffectCamera_GetView(&viewMatrix));
        Emitter_ApplyDepthFade(emitter, viewPos.z, &color[3]);
        if (!color[3])
            return 0;
        if (outDepth)
            *outDepth = viewPos.z;
    } else if (outDepth) {
        Vec3 viewPos;
        float x = matrix->matrix.m[12], y = matrix->matrix.m[13], z = matrix->matrix.m[14];
        Vfpu_Vec3Set(&viewPos, x, y, z);
        Mat4_TransformPoint(
            (float *)&viewPos, (const float *)&viewPos, (const float *)EffectCamera_GetView(&viewMatrix));
        *outDepth = viewPos.z;
    }
    return 1;
}
}

unsigned char Particle_GetDepth(Addr particle, Emitter *emitter, int *matrixArg, float *depth)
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
    Addr matrix;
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

void Particle_DrawPoint(Particle *particle, Addr emitter, Addr pack)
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
    Particle_DrawPointShape((Addr)particle, (int)texCount, particle->node & 0xFFFF);
}

void Particle_DrawModel(Particle *particle, Emitter *emitter, Addr arg2)
{
    ParticlePool_GetMatrix(particle->node);
    if (!particle->model) {
        return;
    }
    EffectModel_Draw((EffectModel *)particle->model);
}

void Particle_DrawTrail(Particle *particle, Emitter *emitter, void *pack)
{
    unsigned int texCount = 0;
    Vec3 scale;
    ParticleNode *matrix;
    if (particle->texture >= 0) {
        EffectPack_BindTexture((EffectPack *)pack, particle->texture, 0, emitter->textureWrap);
        texCount = 1;
    }
    if (particle->previousTexture >= 0) {
        EffectPack_BindTexture((EffectPack *)pack, particle->previousTexture, 0, emitter->textureWrap2);
        texCount = (texCount + 1) & 0xFF;
    }
    EffectRender_SetDepthTest(particle, KeyAnim_IsFlag4((KeyAnim *)particle->textureAnim));
    if (g_EffectTexCount != texCount)
        g_EffectTexCount = texCount;
    scale = particle->scale;
    matrix = (ParticleNode *)ParticlePool_GetMatrix(particle->node);
    int zoom = (unsigned int)(((Effect *)EffectContext_GetEffect())->flags & EFFECT_HAS_SCALE) >> 2;
    if (zoom) {
        scale.x *= ((Effect *)EffectContext_GetEffect())->scale.x;
        scale.y *= ((Effect *)EffectContext_GetEffect())->scale.y;
    }
    Trail_Draw(particle->model, (int)scale.z, (Addr)matrix, texCount, matrix->color, scale.y, scale.x);
}

typedef struct Quad0 {
    char b[0x30];
} Quad0;

typedef struct Quad1 {
    char b[0x50];
} Quad1;

extern "C" {
extern Quad0 D_08A1F7C8;
extern Quad1 D_08A1F7F8;
}

void Particle_DrawShape(Particle *particle, int mode, int node, void *matrix)
{
    Mat4 identity;
    void *verts;
    g_EffectColor = (((ParticleNode *)matrix)->color[1] << 8 | ((ParticleNode *)matrix)->color[0]) |
                    (((ParticleNode *)matrix)->color[3] << 24 | ((ParticleNode *)matrix)->color[2] << 16);
    sceGuColor(g_EffectColor);
    Vfpu_Mat4Identity(&identity);
    sceGuSetMatrix(GU_MATRIX_TEXTURE, &identity);
    sceGuTexOffset(0.0f, 0.0f);
    sceGuSetMatrix(GU_MATRIX_WORLD, &((ParticleNode *)matrix)->matrix);
    switch (mode) {
    case 0: {
        Quad0 quad;
        memcpy(&quad, &D_08A1F7C8, sizeof(quad));
        verts = sceGuGetMemory(sizeof(quad));
        sceVfpuMemcpy((unsigned int *)verts, (const unsigned int *)&quad, sizeof(quad));
        sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)GU_VERTEX_POS, 4, 0, verts);
        break;
    }
    case 1: {
        Quad1 quad;
        memcpy(&quad, &D_08A1F7F8, sizeof(quad));
        verts = sceGuGetMemory(sizeof(quad));
        sceVfpuMemcpy((unsigned int *)verts, (const unsigned int *)&quad, sizeof(quad));
        sceGuEnable(GU_TEXTURE);
        sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)(GU_VERTEX_UV | GU_VERTEX_POS), 4, 0, verts);
        sceGuDisable(GU_TEXTURE);
        break;
    }
    }
}

void Particle_DrawPointShape(Addr particle, int mode, unsigned short node)
{
    ParticleNode *matrix = (ParticleNode *)ParticlePool_GetMatrixOrNull((short)node);
    switch (mode) {
    case 0: {
        void *vertex = sceGuGetMemory(0xC);
        Vfpu_Vec3Set(vertex, matrix->matrix.m[12], matrix->matrix.m[13], matrix->matrix.m[14]);
        sceGuDrawArray(GU_POINTS, (void *)GU_VERTEX_POS, 1, 0, vertex);
    } break;
    case 1: {
        void *vertex = sceGuGetMemory(0xC);
        Vfpu_Vec3Set(vertex, matrix->matrix.m[12], matrix->matrix.m[13], matrix->matrix.m[14]);
        sceGuDrawArray(GU_POINTS, (void *)GU_VERTEX_POS, 1, 0, vertex);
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

void Particle_InitTrail(Addr particle, void *arg1)
{
    UAddr trail;
    int maxPoints;
    unsigned char pos[12];
    maxPoints = 0x1E;
    ((Particle *)particle)->state |= PARTICLE_IS_TRAIL;
    sceVfpuMemcpy((unsigned int *)pos, (const unsigned int *)&((Particle *)particle)->velocity, 0xC);
    trail = (UAddr)Trail_New(maxPoints, (const Vec3 *)pos);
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
    Particle_UpdateBlurStub((Addr)emitter);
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

void Particle_Draw(Particle *particle, Emitter *emitter, Addr pack)
{
    if (particle->flags & PARTICLE_VISIBLE) {
        switch (emitter->kind) {
        case EMITTER_QUADS:
            Particle_DrawQuad(particle, emitter, (void *)pack);
            break;
        case EMITTER_POINTS:
            Particle_DrawPoint(particle, (Addr)emitter, pack);
            break;
        case EMITTER_MODELS:
            Particle_DrawModel(particle, emitter, pack);
            break;
        case EMITTER_TRAILS:
            Particle_DrawTrail(particle, emitter, (void *)pack);
            break;
        case EMITTER_LIGHTS:
        case EMITTER_BURST:
        case EMITTER_DISTORTION:
        case EMITTER_FLARES:
            break;
        }
    }
    particle->flags &= ~PARTICLE_NEW;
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

void Particle_DrawBlur(Particle *particle, Emitter *emitter, Addr arg2)
{
    if (!emitter || !particle) {
        return;
    }
    int mode = ColorKeys_GetBlend((void *)AS_POINTER(*(int *)&emitter->colorKeys));
    if (mode == EFFECT_BLEND_ALPHA) {
        sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
    } else if (mode == EFFECT_BLEND_ADD) {
        sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_FIXED, 0, 0xFFFFFFFF);
    } else if (mode == EFFECT_BLEND_SUBTRACT) {
        sceGuBlendFunc(GU_REVERSE_SUBTRACT, GU_SRC_ALPHA, GU_FIXED, 0, 0xFFFFFFFF);
    } else if (mode == EFFECT_BLEND_BY_COLOR) {
        sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_OTHER_COLOR, 0, 0);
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

void Particle_DrawKind9(Particle *particle, Emitter *emitter, Addr arg2)
{
    EffectKind9Arg arg;
    float x = 0.0f, y = x, z = y;
    if (particle && emitter) {
        ParticleNode *node = (ParticleNode *)ParticlePool_GetMatrix(particle->node);
        if (!(emitter->flags & EMITTER_ON_SCREEN)) {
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

void Particle_DrawScreen(void *particle, Emitter *emitter, Addr pack)
{
    switch (emitter->kind) {
    case EMITTER_BURST:
        Particle_DrawBurst((Particle *)particle, emitter, pack);
        break;
    case EMITTER_DISTORTION:
        Particle_DrawKind6((Particle *)particle, emitter, pack);
        break;
    case EMITTER_BLUR:
        Particle_DrawBlur((Particle *)particle, emitter, pack);
        break;
    case EMITTER_ZOOM:
        Particle_DrawKind9((Particle *)particle, emitter, pack);
        break;
    }
}

static __inline int Flip(Emitter *emitter)
{
    return ((unsigned)(emitter->flags & EMITTER_ON_SCREEN)) >> 4;
}

void Particle_UpdateMove(void *particle, Emitter *emitter)
{
    Vec3 move;
    Vec3 force;
    float dt = EffectTime_GetParticleStep();
    int flip = Flip(emitter);
    if (((Particle *)particle)->flags & PARTICLE_FROZEN) {
        ((Particle *)particle)->state &= ~PARTICLE_SPAWNS_CHILDREN;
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
            case PARTICLE_FORCE_WORLD:
                Particle_GetForceWorld((Addr)particle, &force, r);
                break;
            case PARTICLE_FORCE_LOCAL:
                Particle_GetForceLocal((Particle *)particle, &force, r);
                break;
            case PARTICLE_FORCE_ROTATED:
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
    case ROTATION_FACE_CAMERA:
    case ROTATION_FACE_CAMERA_OFFSET:
        if (KeyAnim_IsFlag4((KeyAnim *)particle->offsetAnim))
            Mat4_RotateYXZ((Mat4 *)((Mat44A *)&particle->matrix), (Mat4 *)((Mat44A *)&particle->matrix),
                particle->rotation.x, particle->rotation.y, particle->rotation.z);
        else
            sceVfpuMatrix4RotZ(((Mat44A *)&particle->matrix), ((Mat44A *)&particle->matrix), particle->rotation.z);
        break;
    case ROTATION_UPRIGHT:
    case ROTATION_UPRIGHT_OFFSET:
        if (KeyAnim_IsFlag4((KeyAnim *)particle->offsetAnim))
            Mat4_RotateYXZ((Mat4 *)((Mat44A *)&particle->matrix), (Mat4 *)((Mat44A *)&particle->matrix),
                particle->rotation.x, particle->rotation.y, particle->rotation.z);
        else {
            sceVfpuMatrix4RotX(rotX, rotX, particle->rotation.x);
            sceVfpuMatrix4RotZ(rotZ, rotZ, particle->rotation.z);
            Vfpu_Mat4Mul(((Mat44A *)&particle->matrix), rotX, rotZ);
        }
        break;
    case ROTATION_FREE:
    case ROTATION_FREE_FLAT:
    case ROTATION_FREE_SIDEWAYS:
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
    if (particle->flags & PARTICLE_FIXED_MATRIX)
        return;
    if (mode == ROTATION_ALONG_MOTION) {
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
        if (particle->state & PARTICLE_IS_MODEL) {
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
    case EMITTER_MODELS:
        Particle_UpdateModelSpeed(particle, emitter);
        break;
    case EMITTER_LIGHTS:
        Particle_AddLight(particle, emitter);
        break;
    case EMITTER_BURST:
        Particle_UpdateSpin(particle, emitter);
        break;
    case EMITTER_TRAILS:
        Particle_MarkTrailDirty(particle, emitter);
        break;
    case EMITTER_FLARES:
        Particle_BuildFlare(particle, emitter);
        break;
    case EMITTER_BLUR:
        Particle_UpdateBlur(particle, emitter);
        break;
    }
}

#define MOVING()                                                                                                       \
    ((effect->flags & EFFECT_HAS_POSITION) || (effect->flags & EFFECT_HAS_ROTATION) ||                                 \
        (effect->flags & EFFECT_HAS_SCALE) || (effect->flags & EFFECT_HAS_MATRIX))
#define APPLY(M)                                                                                                       \
    if (cam)                                                                                                           \
        Vfpu_Mat4TransformVec4(out->m[3], M, out->m[3]);                                                               \
    else                                                                                                               \
        Vfpu_Mat4Mul(out, M, out)

static inline void TexSize(EffectPack *pack, signed char id, int *w, int *h)
{
    for (int i = 0; i < pack->textureCount; i++)
        if (EffectTexture_GetId(pack->textures[i]) == id)
            EffectTexture_GetSize(pack->textures[i], w, h);
}

static inline Mat44A *CopyMat(Mat44A *dest, const Mat44A *src)
{
    if (dest) {
        *dest = *src;
        return dest;
    }
    return 0;
}

FORCE_INLINE void UpdateNodeModel(Particle *particle, ParticleNode *node)
{
    EffectModel_SetAlpha((EffectModel *)particle->model, node->color[3] / 255.0f);
    unsigned int color;
    EffectModel *model = (EffectModel *)particle->model;
    color = node->color[1] << 8 | node->color[0];
    color |= node->color[3] << 24;
    color |= node->color[2] << 16;
    EffectModel_SetColor(model, color);
    EffectModel_SetPosition((EffectModel *)particle->model, node->matrix.m[12], node->matrix.m[13], node->matrix.m[14]);
    EffectModel_SetRotation((EffectModel *)particle->model, (Mat44A *)&node->matrix);
    EffectModel_SetSpeed((EffectModel *)particle->model, particle->motionId, EffectTime_GetStep());
    EffectModel_SetScale((EffectModel *)particle->model, &particle->scale);
    EffectModel_UpdateMatrix((EffectModel *)particle->model);
}

FORCE_INLINE void PauseModel(Particle *particle)
{
    if ((((Effect *)EffectContext_GetEffect())->flags & EFFECT_PAUSED) || EffectSystem_IsPaused())
        EffectModel_SetPaused((EffectModel *)particle->model, 1);
    else
        EffectModel_SetPaused((EffectModel *)particle->model, 0);
}

FORCE_INLINE void AddBonePos(Effect *effect, Vec3 &pos, Vec4A &t)
{
    Bone_LoadPositionOrZero(
        (Vec4 *)&t, (REF(Model) *)AS_POINTER(effect->skeleton), g_EffectRenderContext.kind - ATTACH_BONE_FIRST);
    Vfpu_Vec3Add(&pos, (Vec3 *)&t, &pos);
}

FORCE_INLINE void ScaleByEffect(Effect *effect, Vec3 &scl, int rel)
{
    if (rel && !g_EffectRenderContext.noScale)
        Vfpu_Vec3Mul(&scl, &scl, &effect->scale);
}

FORCE_INLINE float GetRadius(Vec3 &scl)
{
    float radius;
    if (scl.x > scl.y)
        radius = scl.x;
    else
        radius = scl.y;
    radius *= 1.5f;
    return radius;
}

FORCE_INLINE void ScaleMatrix(Mat44A &m, Vec3 &scl)
{
    Mat4_ScaleRow0((Mat4 *)&m, (Vec4A *)&m, scl.x);
    Mat4_ScaleRow1((Mat4 *)&m, &m, scl.y);
    Mat4_ScaleRow2((Mat4 *)&m, &m, scl.z);
}

FORCE_INLINE void AddModelPosXz(Effect *effect, Vec3 &pos, Vec4A &t)
{
    Model_GetPosition((Model *)AS_POINTER(effect->skeleton), &t);
    pos.x += t.x;
    pos.z += t.z;
}

FORCE_INLINE void AddModelPos(Effect *effect, Vec3 &pos, Vec4A &t)
{
    Model_GetPosition((Model *)AS_POINTER(effect->skeleton), &t);
    Vfpu_Vec3Add(&pos, (Vec3 *)&t, &pos);
}

FORCE_INLINE Mat44A *UseMatrix(Mat44A *a, Mat44A *t)
{
    Vfpu_Mat4Copy(a, t);
    return a;
}

FORCE_INLINE void AddEyePos(Vec3 &pos, Vec3 &t)
{
    EffectCamera_GetEye(&t);
    Vfpu_Vec3Add(&pos, &t, &pos);
}

FORCE_INLINE void TransformScaledOffset(Particle *particle, Vec3 *scale, Vec3 *oofs, Vec3 &offset, Vec3 &t)
{
    t.x = scale->x;
    t.y = scale->y;
    t.z = scale->z;
    Vfpu_Vec3Mul(&offset, oofs, &t);
    Mat4_TransformDir((float *)&offset, (float *)&offset, (float *)((Mat44A *)&particle->matrix));
}

FORCE_INLINE void TransformScaledOffsetB(Particle *particle, Vec3 *scale, Vec3 *oofs, Vec3 &offset, Vec3 &t)
{
    t.x = scale->x;
    t.y = scale->y;
    t.z = scale->z;
    Vfpu_Vec3Mul(&offset, oofs, &t);
    Mat4_TransformDir((float *)&offset, (float *)&offset, (float *)((Mat44A *)&particle->matrix));
}

FORCE_INLINE void MulPost(Particle *particle, Mat44A *out, Mat44A &m, Mat44A &n, Mat44A *post)
{
    if (post) {
        Vfpu_Mat4Mul(&n, ((Mat44A *)&particle->matrix), post);
        Vfpu_Mat4Mul(out, &n, &m);
    } else if (particle->model && g_EffectRenderContext.mode == EMITTER_MODELS) {
        Vfpu_Mat4Copy(out, ((Mat44A *)&particle->matrix));
    } else {
        Vfpu_Mat4Mul(out, ((Mat44A *)&particle->matrix), &m);
    }
}

FORCE_INLINE void MovePosWithEffect(Effect *effect, Vec3 &pos, int linked, int rel)
{
    if (MOVING() && !linked && !g_EffectRenderContext.noScale) {
        if (rel)
            Mat4_TransformPoint((float *)&pos, (float *)&pos, (float *)&effect->local);
        else
            Mat4_TransformPoint((float *)&pos, (float *)&pos, (float *)&effect->world);
    }
}

FORCE_INLINE void PlaceMatrix(Effect *effect, Mat44A *out, Mat44A *cam, Mat44A *par, Vec3 &pos, int linked, int rel)
{
    if (par) {
        par->m[3][0] = 0.0f;
        par->m[3][1] = 0.0f;
        par->m[3][2] = 0.0f;
        Vfpu_Mat4Mul(out, par, out);
    }
    out->m[3][0] += pos.x;
    out->m[3][1] += pos.y;
    out->m[3][2] += pos.z;
    if (g_EffectRenderContext.kind != ATTACH_SCREEN_CENTER && MOVING() && !linked && !g_EffectRenderContext.noScale) {
        if (rel) {
            APPLY(&effect->local);
        } else {
            APPLY(&effect->world);
        }
    }
}

FORCE_INLINE void MoveAndScale(
    Particle *particle, Mat44A *out, Mat44A &m, Mat44A &n, Vec3 *oofs, Vec3 &scl, Vec4A &parent)
{
    Vfpu_Vec4Set(&parent, oofs->x, oofs->y, oofs->z, 1.0f);
    ScaleMatrix(m, scl);
    Vfpu_Mat4Translate(&n, &m, &parent);
    Vfpu_Mat4Mul(out, ((Mat44A *)&particle->matrix), &n);
}

FORCE_INLINE Mat44A *TurnByCamera(Vec3 &pos, Mat44A *a, Mat44A &t)
{
    EffectCamera_GetBasis((Mat44 *)&t);
    Mat4_TransformPoint((float *)&pos, (float *)&pos, (float *)&t);
    return UseMatrix(a, &t);
}

FORCE_INLINE Mat44A *TurnByModel(Effect *effect, Vec3 &pos, Mat44A *a, Mat44A &t)
{
    Model_GetRotation((REF(char) *)AS_POINTER(effect->skeleton), &t);
    Mat4_TransformPoint((float *)&pos, (float *)&pos, (float *)&t);
    return UseMatrix(a, &t);
}

FORCE_INLINE Mat44A *TurnByBone(Effect *effect, Vec3 &pos, Mat44A *a, Mat44A &t)
{
    Bone_LoadRotation(
        (float *)&t, (REF(Model) *)AS_POINTER(effect->skeleton), g_EffectRenderContext.kind - ATTACH_BONE_FIRST);
    Mat4_TransformPoint((float *)&pos, (float *)&pos, (float *)&t);
    return UseMatrix(a, &t);
}

FORCE_INLINE void ScaleFromOrigin(Effect *effect, Vec3 &pos, Vec3 *org, Vec3 &t)
{
    Vfpu_Vec3Sub(&t, &pos, org);
    if (!g_EffectRenderContext.noScale)
        Vfpu_Vec3Mul(&t, &t, &effect->scale);
    Vfpu_Vec3Add(&pos, org, &t);
}

FORCE_INLINE void GetTextureSize(int id, int &w, int &h)
{
    if (id >= 0)
        TexSize(g_EffectRenderContext.pack, id, &w, &h);
    else {
        w = 1;
        h = 1;
    }
}

FORCE_INLINE void AddNodePos(ParticleNode *node, Vec3 &pos, Vec3 &t)
{
    float x = node->matrix.m[12], y = node->matrix.m[13], z = node->matrix.m[14];
    Vfpu_Vec3Set(&t, x, y, z);
    Vfpu_Vec3Add(&pos, &pos, &t);
}

FORCE_INLINE Mat44A *TurnByNode(ParticleNode *node, Mat44A *a)
{
    Vfpu_Mat4Copy(a, (const Mat44A *)&node->matrix);
    Vfpu_Mat4Orthonormalize(a, a);
    return a;
}

FORCE_INLINE void SetTranslation(Mat44A &n, Vec3 &offset)
{
    n.m[3][0] = offset.x;
    n.m[3][1] = offset.y;
    n.m[3][2] = offset.z;
}

float Particle_BuildMatrix(Particle *particle, Mat44A *out, int arg2)
{
    float radius = 0.0f;
    if (!(particle->flags & PARTICLE_FIXED_MATRIX)) {
        Mat44A m, n;
        Vec3 pos, scl, offset;
        Mat44A a;
        int w, h;
        Mat44A *cam = 0;
        Mat44A *post = 0;
        Mat44A *par = 0;
        int space = g_EffectRenderContext.space;
        int hasOfs = KeyAnim_IsFlag4((KeyAnim *)particle->offsetAnim);
        int ofsScale = (hasOfs != 0) & (g_EffectRenderContext.ofsScale != 0);
        int linked = 0;
        int rel = 0;
        Vfpu_Vec3Set(&pos, 0.0f, 0.0f, 0.0f);
        Vfpu_Vec3Set(&scl, 1.0f, 1.0f, 1.0f);
        Vfpu_Vec3Set(&offset, 1.0f, 1.0f, 1.0f);
        Effect *effect = (Effect *)EffectContext_GetEffect();
        Vec3 *scale = &particle->scale;
        Vec3 *oofs = &particle->offset;
        Vfpu_Mat4Identity(&m);
        Vfpu_Mat4Identity(&n);
        Vfpu_Mat4Identity(out);
        pos = particle->position;
        if (g_EffectRenderContext.follow) {
            rel = 1;
            if (!g_EffectRenderContext.noScale)
                Vfpu_Vec3Mul(&pos, &pos, &effect->scale);
            switch (g_EffectRenderContext.kind) {
            case ATTACH_PARENT_PARTICLE: {
                Particle *parent = (Particle *)ParticlePool_Get(particle->parent);
                if (parent) {
                    int id = parent->node;
                    if (id >= 0) {
                        ParticleNode *node = (ParticleNode *)ParticlePool_GetMatrixOrNull(id);
                        Vec3 t;
                        AddNodePos(node, pos, t);
                        if (g_EffectRenderContext.follow == FOLLOW_ROTATION && space != ROTATION_ALONG_MOTION) {
                            par = TurnByNode(node, &a);
                        }
                        linked = 1;
                    }
                }
                break;
            }
            case ATTACH_CAMERA:
            case ATTACH_CAMERA_ON_TOP:
                if (g_EffectRenderContext.follow == FOLLOW_POSITION) {
                    Vec3 t;
                    AddEyePos(pos, t);
                } else if (g_EffectRenderContext.follow == FOLLOW_ROTATION) {
                    Mat44A t;
                    par = TurnByCamera(pos, &a, t);
                }
                break;
            case ATTACH_MODEL:
                if (effect->skeleton) {
                    if (g_EffectRenderContext.follow == FOLLOW_POSITION) {
                        Vec4A t;
                        AddModelPos(effect, pos, t);
                    } else if (g_EffectRenderContext.follow == FOLLOW_ROTATION) {
                        Mat44A t;
                        par = TurnByModel(effect, pos, &a, t);
                    }
                }
                break;
            case ATTACH_MODEL_XZ:
                if (effect->skeleton) {
                    if (g_EffectRenderContext.follow == FOLLOW_POSITION) {
                        Vec4A t;
                        AddModelPosXz(effect, pos, t);
                    } else if (g_EffectRenderContext.follow == FOLLOW_ROTATION) {
                        Mat44A t;
                        Model_GetRotation((REF(char) *)AS_POINTER(effect->skeleton), &t);
                        Vfpu_Mat4Copy(&a, &t);
                        par = &a;
                        a.m[3][1] = 0.0f;
                        Mat4_TransformPoint((float *)&pos, (float *)&pos, (float *)&a);
                    }
                }
                break;
            default:
                if ((unsigned)g_EffectRenderContext.kind >= ATTACH_BONE_FIRST &&
                    (unsigned)g_EffectRenderContext.kind < ATTACH_BONE_END) {
                    if (effect->skeleton) {
                        if (g_EffectRenderContext.follow == FOLLOW_POSITION) {
                            Vec4A t;
                            AddBonePos(effect, pos, t);
                        } else if (g_EffectRenderContext.follow == FOLLOW_ROTATION) {
                            Mat44A t;
                            par = TurnByBone(effect, pos, &a, t);
                        }
                    }
                }
                break;
            }
        } else if (g_EffectRenderContext.kind) {
            Vec3 t;
            Vec3 *org = &particle->origin;
            rel = 1;
            ScaleFromOrigin(effect, pos, org, t);
        }
        switch (g_EffectRenderContext.mode) {
        case EMITTER_QUADS: {
            int id = particle->texture;
            GetTextureSize(id, w, h);
            if (!g_EffectRenderContext.onScreen) {
                scl.x = scale->x;
                scl.y = scale->y;
                scl.z = scale->z;
            } else {
                scl.x = scale->x;
                scl.y = scale->y;
                scl.z = scale->z;
                space = ROTATION_FREE;
            }
            break;
        }
        case EMITTER_MODELS:
            scl.x = 1.0f;
            scl.y = 1.0f;
            scl.z = 1.0f;
            if (g_EffectRenderContext.onScreen)
                space = ROTATION_FREE;
            break;
        case EMITTER_POINTS:
            MovePosWithEffect(effect, pos, linked, rel);
            Vfpu_Mat4Translate(out, out, &pos);
            return radius;
        case EMITTER_BURST:
        case EMITTER_DISTORTION:
            scl = *scale;
            {
                int v = ROTATION_FREE;
                if (!g_EffectRenderContext.onScreen)
                    v = ROTATION_FACE_CAMERA;
                space = v;
            }
            break;
        case EMITTER_TRAILS:
            scl.x = 1.0f;
            scl.y = 1.0f;
            scl.z = 1.0f;
            ofsScale = 0;
            break;
        case EMITTER_FLARES:
            scl.x = 1.0f;
            scl.y = 1.0f;
            break;
        }
        switch (space) {
        case ROTATION_FACE_CAMERA:
        case ROTATION_FACE_CAMERA_OFFSET:
            cam = (Mat44A *)EffectContext_GetInverseView();
            break;
        case ROTATION_UPRIGHT:
        case ROTATION_UPRIGHT_OFFSET:
            cam = (Mat44A *)EffectContext_GetUprightRotation();
            break;
        case ROTATION_FREE:
            ScaleByEffect(effect, scl, rel);
            break;
        case ROTATION_FREE_FLAT:
            post = (Mat44A *)EffectContext_GetRotX();
            ScaleByEffect(effect, scl, rel);
            break;
        case ROTATION_FREE_SIDEWAYS:
            post = (Mat44A *)EffectContext_GetRotY();
            ScaleByEffect(effect, scl, rel);
            break;
        case ROTATION_ALONG_MOTION:
            break;
        }
        if (cam) {
            if ((effect->flags & EFFECT_HAS_SCALE) && !g_EffectRenderContext.noScale)
                Vfpu_Vec3Mul(&scl, &scl, &effect->scale);
            if (space == ROTATION_FACE_CAMERA || space == ROTATION_UPRIGHT) {
                if ((effect->flags & EFFECT_HAS_SCALE) && !rel && !g_EffectRenderContext.noScale)
                    Vfpu_Vec3Mul(&pos, &pos, &effect->scale);
                if (hasOfs) {
                    if (ofsScale) {
                        Vec3 t;
                        TransformScaledOffset(particle, scale, oofs, offset, t);
                    } else {
                        Mat4_TransformDir((float *)&offset, (float *)oofs, (float *)((Mat44A *)&particle->matrix));
                    }
                    Vfpu_Vec3Add(&pos, &pos, &offset);
                    ScaleMatrix(m, scl);
                    Vfpu_Mat4Mul(out, cam, &m);
                } else {
                    ScaleMatrix(m, scl);
                    Vfpu_Mat4Mul(&n, ((Mat44A *)&particle->matrix), &m);
                    Vfpu_Mat4Mul(out, cam, &n);
                }
                // Never used: they only keep the size of the stack frame, here and below
                {
                    Mat44A u[3];
                    Vec4A uv[3];
                }
                PlaceMatrix(effect, out, cam, par, pos, linked, rel);
            } else {
                if (hasOfs) {
                    if (ofsScale) {
                        Vec3 t;
                        TransformScaledOffset(particle, scale, oofs, offset, t);
                    } else {
                        Mat4_TransformDir((float *)&offset, (float *)oofs, (float *)((Mat44A *)&particle->matrix));
                    }
                }
                ScaleMatrix(m, scl);
                Vfpu_Mat4Mul(&n, ((Mat44A *)&particle->matrix), &m);
                if (hasOfs) {
                    SetTranslation(n, offset);
                }
                Vfpu_Mat4Mul(out, cam, &n);
                {
                    Mat44A u[3];
                    Vec4A uv[3];
                }
                PlaceMatrix(effect, out, cam, par, pos, linked, rel);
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
                    ScaleMatrix(m, scl);
                    Vfpu_Mat4Mul(out, &n, &m);
                } else {
                    Vec4A parent;
                    MoveAndScale(particle, out, m, n, oofs, scl, parent);
                }
                if (post)
                    Vfpu_Mat4Mul(out, out, post);
            } else {
                ScaleMatrix(m, scl);
                MulPost(particle, out, m, n, post);
            }
            {
                Mat44A u[3];
                Vec4A uv[3];
            }
            PlaceMatrix(effect, out, cam, par, pos, linked, rel);
        }
        if (g_EffectRenderContext.emitter->flags & EMITTER_ON_SCREEN)
            out->m[3][2] = 0.0f;
        radius = GetRadius(scl);
    }
    if ((particle->flags & PARTICLE_FIXED_MATRIX) && out)
        CopyMat(out, ((Mat44A *)&particle->matrix));
    if (particle->model && g_EffectRenderContext.mode == EMITTER_MODELS) {
        PauseModel(particle);
        Mat44A work[14];
        Vec3 last;
        ParticleNode *node = (ParticleNode *)ParticlePool_GetMatrix(particle->node);
        UpdateNodeModel(particle, node);
    }
    return radius;
}

extern "C" {
}

bool Particle_Setup(Particle *particle, ParticleSpawn *particleSpawn)
{
    Emitter *emitter = particleSpawn->emitter;
    Mat4A m;
    particle->time = 0.0f;
    particle->stateFlags = 0;
    if (emitter->particleLife) {
        particle->life = emitter->particleLife;
    } else {
        particle->life = 0.0f;
        particle->state |= PARTICLE_ENDLESS;
    }
    bool b = !(emitter->flags2 & EMITTER_FOLLOW_MASK) && !(emitter->fC0 < 0.0f);
    particle->state = (particle->state & ~16) | ((b & 1) << 4);
    unsigned t = ((unsigned)(emitter->flags2 & EMITTER_BLEND_MASK) >> 3) & 3;
    particle->flags = (particle->flags & ~PARTICLE_BLEND_MASK) | t;
    particle->timeScale = 1.0f;
    if (emitter->timeScaleRandom)
        particle->timeScale += Random_FloatSigned() * 0.01f * emitter->timeScaleRandom;
    particle->fallSpeed = 0.0f;
    particle->origin = particleSpawn->origin;
    particle->position = particleSpawn->position;
    particle->velocity = particleSpawn->velocity;
    particle->parent = particleSpawn->parent;
    sceVfpuMemset((unsigned char *)particle->spawnTimes, 0, 0x80);
    particle->spawnTimes[particleSpawn->index] = particleSpawn->time;
    particle->flags |= PARTICLE_NEW;
    int each = 1;
    if (emitter->kind == EMITTER_BLUR)
        each = 0;
    TextureAnim_Init((TextureKeyAnim *)particle->textureAnim, (Addr)emitter->textureKeys);
    ScaleAnim_Init((ScaleKeyAnim *)particle->scaleAnim, (Addr)emitter->scaleKeys, each);
    SpeedAnim_Init((SpeedKeyAnim *)particle->speedAnim, (Addr)emitter->speedKeys);
    ColorAnim_Init((ColorKeyAnim *)particle->colorAnim, emitter->colorKeys);
    ForceAnim_Init(particle->forceAnim, emitter->forceKeys);
    RotAnim_Init((RotKeyAnim *)particle->rotationAnim, (Addr)emitter->rotationKeys);
    OffsetAnim_Init(particle->offsetAnim, (Addr)emitter->offsetKeys);
    switch (emitter->kind) {
    case EMITTER_MODELS:
        Particle_InitModel(particle, emitter);
        break;
    case EMITTER_BURST:
        Particle_InitBurst(particle, emitter);
        break;
    case EMITTER_TRAILS:
        Particle_InitTrail((Addr)particle, emitter);
        break;
    case EMITTER_LIGHTS:
    case EMITTER_DISTORTION:
    case EMITTER_FLARES:
        break;
    case -100:
        break;
    }
    Vfpu_Mat4Identity(&m);
    sceVfpuMatrix4RotX(&m, &m, particle->velocity.x);
    sceVfpuMatrix4RotY(&m, &m, particle->velocity.y);
    sceVfpuMatrix4RotZ(&m, &m, particle->velocity.z);
    sceVfpuQuaternionFromMatrix(&particle->quaternion, &m);
    int n = emitter->kind == EMITTER_POINTS ? ROTATION_FREE : RotationKeys_GetMode((char *)emitter->rotationKeys);
    int r = func_08956138((char *)emitter->rotationKeys);
    particle->f244 = r;
    Particle_UpdateRotation(particle, n, r);
    return true;
}

void Particle_Update(void *particle, Emitter *emitter)
{
    int kind;
    if (!(((Particle *)particle)->state & PARTICLE_DEAD)) {
        Particle *parent = (Particle *)ParticlePool_Get(((Particle *)particle)->parent);
        if (parent && parent->node < 0)
            ((Particle *)particle)->parent = -1;
        kind = emitter->kind;
        EffectTime_SetParticleStep(EffectTime_GetStep() * ((Particle *)particle)->timeScale);
        if (EffectTime_GetTag() && KeyAnim_IsConstant((KeyAnim *)(((Particle *)particle)->colorAnim)) &&
            !((Particle *)particle)->alpha)
            ((Particle *)particle)->state &= ~PARTICLE_ENDLESS;
        if (emitter->flags2 & EMITTER_FOLLOW_MASK &&
            PositionKeys_GetAttachKind((char *)AS_POINTER(emitter->positionKeys)) == ATTACH_PARENT_PARTICLE) {
            void *parentEmitter = (void *)EmitterPool_Get(emitter->parentEmitter);
            if (!parentEmitter || !Emitter_HasParticle((Addr)parentEmitter, ((Particle *)particle)->parent)) {
                ((Particle *)particle)->state &= ~PARTICLE_ENDLESS;
                ((Particle *)particle)->life = 0.0f;
            }
        }
        if (!(((Particle *)particle)->state & PARTICLE_ENDLESS)) {
            ((Particle *)particle)->life -= EffectTime_GetParticleStep();
            if (((Particle *)particle)->life < 0.0f && ((Particle *)particle)->time != 0.0f) {
                if (kind == EMITTER_TRAILS && ((Particle *)particle)->alpha &&
                    !Trail_IsDone((Trail *)(((Particle *)particle)->model))) {
                    Trail_DropOldest((Trail *)(((Particle *)particle)->model), 1.0f);
                    goto end;
                }
                ((Particle *)particle)->state |= PARTICLE_DEAD;
                goto end;
            }
        }
        if (KeyAnim_IsActive((KeyAnim *)(((Particle *)particle)->textureAnim)))
            TextureAnim_Update(
                (TextureKeyAnim *)(((Particle *)particle)->textureAnim), (Addr)((char *)emitter->textureKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Particle *)particle)->uvAnim)))
            UvAnim_Update(((Particle *)particle)->uvAnim, (Addr)((char *)emitter->uvKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Particle *)particle)->uvAnim2)))
            UvAnim_Update(((Particle *)particle)->uvAnim2, (Addr)((char *)emitter->uvKeys2));
        if (KeyAnim_IsActive((KeyAnim *)(((Particle *)particle)->scaleAnim)))
            ScaleAnim_Update((ScaleKeyAnim *)(((Particle *)particle)->scaleAnim), (Addr)((char *)emitter->scaleKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Particle *)particle)->speedAnim)))
            SpeedAnim_Update((SpeedKeyAnim *)(((Particle *)particle)->speedAnim), (Addr)((char *)emitter->speedKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Particle *)particle)->rotationAnim)))
            RotAnim_Update((RotKeyAnim *)(((Particle *)particle)->rotationAnim), (Addr)((char *)emitter->rotationKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Particle *)particle)->colorAnim)))
            ColorAnim_Update(((Particle *)particle)->colorAnim, (Addr)((char *)emitter->colorKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Particle *)particle)->forceAnim)) ||
            KeyAnim_IsFlag4((KeyAnim *)(((Particle *)particle)->forceAnim)))
            ForceAnim_Update((ForceKeyAnim *)(((Particle *)particle)->forceAnim), (char *)emitter->forceKeys);
        if (KeyAnim_IsActive((KeyAnim *)(((Particle *)particle)->offsetAnim)))
            OffsetAnim_Update(((Particle *)particle)->offsetAnim, (Addr)((char *)emitter->offsetKeys));
        Particle_UpdateMove(particle, emitter);
        {
            int k = kind;
            DispatchParticleUpdate((Particle *)particle, emitter, k);
        }
        int n = ROTATION_FREE;
        int k, m;
        if (emitter->kind != EMITTER_POINTS)
            n = RotationKeys_GetMode((char *)emitter->rotationKeys);
        k = n;
        m = func_08956138((char *)emitter->rotationKeys);
        if (((Particle *)particle)->time == 0.0f) {
            Particle_UpdateRotation((Particle *)particle, k, m);
        } else if (n == ROTATION_ALONG_MOTION) {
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

FORCE_INLINE void SetScreenMatrices(Mat44A &m1, Mat44A &m2, Mat44A &world, Vec3WA &at, Vec3WA &eye, Vec3WA &up)
{
    Set(&at, 0.0f, 0.0f, 0.0f);
    Set(&eye, 0.0f, 0.0f, 1.0f);
    Set(&up, 0.0f, 1.0f, 0.0f);
    Vfpu_Mat4Identity(&m2);
    sceVfpuOrthoMatrix(&m2, 0.0f, 480.0f, 272.0f, 0.0f, 0.01f, 3000.0f);
    sceGuSetMatrix(GU_MATRIX_PROJECTION, &m2);
    Vfpu_Mat4Identity(&m1);
    Vfpu_Mat4LookAt(&m1, &eye, &at, &up);
    sceGuSetMatrix(GU_MATRIX_VIEW, &m1);
    Vfpu_Mat4Identity(&world);
    sceGuSetMatrix(GU_MATRIX_WORLD, &world);
}

FORCE_INLINE void SetBurstBlend(int blend, int one, int two)
{
    if (blend == EFFECT_BLEND_ALPHA)
        sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
    else if (blend == one)
        sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_FIXED, 0, -1);
    else if (blend == two)
        sceGuBlendFunc(GU_REVERSE_SUBTRACT, GU_SRC_ALPHA, GU_FIXED, 0, -1);
    else if (blend == EFFECT_BLEND_BY_COLOR)
        sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_OTHER_COLOR, 0, 0);
}

FORCE_INLINE void SetCenterVertex(TexColorVertex *cur, Vec3 &screenPos, float iu, float iv, float a, float b, float d,
    float rx, float ry, unsigned char *c, unsigned int color)
{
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
}

FORCE_INLINE void CloseBurst(TexColorVertex *cur, TexColorVertex *vertex)
{
    cur->x = vertex[1].x;
    cur->y = vertex[1].y;
    cur->z = 0.0f;
    cur->u = vertex[1].u;
    cur->v = vertex[1].v;
    cur->color = vertex[1].color;
}

void Particle_DrawBurst(Particle *particle, Emitter *emitter, Addr arg2)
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
    float rotX, rotY, rotZ;
    size = particle->scale;
    lim = size.z;
    a = particle->textureTime;
    b = particle->distortU;
    d = particle->distortV;
    rotX = particle->rotation.x;
    rotY = particle->rotation.y;
    rotZ = particle->rotation.z;
    if (rotX > 0.0f)
        a = rotX * 57.29578f;
    if (rotY > 0.0f)
        b = rotY * 57.29578f;
    if (rotZ > 0.0f)
        d = rotZ * 57.29578f;
    node = (ParticleNode *)ParticlePool_GetMatrix(particle->node);
    c = node->color;
    if (!(emitter->flags & EMITTER_ON_SCREEN)) {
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
    vertex = sceGuGetMemory(0xF0);
    i = 0;
    cur = vertex;
    for (i = 0, cur = vertex; i < vertexCount; i++, cur++) {
        if (i == 0) {
            SetCenterVertex(cur, screenPos, iu, iv, a, b, d, rx, ry, c, color);
        } else if (i == vertexCount - 1) {
            CloseBurst(cur, vertex);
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
    SetScreenMatrices(m1, m2, world, at, eye, up);
    blend = ColorKeys_GetBlend(emitter->colorKeys);
    SetBurstBlend(blend, one, two);
    sceGuEnable(GU_BLEND);
    sceGuTexOffset(0.0f, 0.0f);
    sceGuTexWrap(GU_REPEAT, GU_REPEAT);
    sceGuEnable(GU_TEXTURE);
    sceGuDrawArray(GU_TRIANGLE_FAN, (void *)GU_VERTEX_TEXTURED, vertexCount, 0, vertex);
}

static inline Vec4 *DepthFade(const Emitter &emitter)
{
    return emitter.depthFade;
}

void Particle_DrawKind6(Particle *o, Emitter *emitter, Addr arg2)
{
    Vec3 size = o->scale;
    Vec3 scr;
    if ((int)size.x == 0)
        return;
    ParticleNode *node = (ParticleNode *)ParticlePool_GetMatrix(o->node);
    if (!(emitter->flags & EMITTER_ON_SCREEN)) {
        Mat4A m3, m1, m2;
        Vec3 p;
        Vfpu_Mat4Identity(&m1);
        m1.m[12] = node->matrix.m[12];
        m1.m[13] = node->matrix.m[13];
        m1.m[14] = node->matrix.m[14];
        Vfpu_Mat4Mul(&m1, EffectCamera_GetView(&m2), &m1);
        p.x = m1.m[12];
        p.y = m1.m[13];
        p.z = m1.m[14];
        if (!(p.z < 0.0f))
            return;
        float k = 1.0f / -p.z;
        Mat4_TransformPoint((float *)&p, (const float *)&p, (const float *)EffectCamera_GetProjection((Mat4 *)&m3));
        Vfpu_Vec3Scale(&p, &p, k);
        scr.x = (p.x * 0.5f + 0.5f) * 480.0f;
        scr.y = (p.y * -0.5f + 0.5f) * 272.0f;
        scr.z = (p.z + 1.0f) * 16777215.0f;
    } else {
        scr.x = node->matrix.m[12];
        scr.y = node->matrix.m[13];
        scr.z = node->matrix.m[14];
    }
    if (DepthFade(*emitter))
        scr.z = -DepthFade(*emitter)->x;
    if (scr.x < 0.0f)
        scr.x = 0.0f;
    else if (scr.x > 480.0f)
        scr.x = 480.0f;
    if (scr.y < 0.0f)
        scr.y = 0.0f;
    else if (scr.y > 272.0f)
        scr.y = 272.0f;
    int mode = ColorKeys_GetBlend((void *)emitter->colorKeys);
    if (mode == EFFECT_BLEND_ALPHA)
        sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
    else if (mode == EFFECT_BLEND_ADD)
        sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_FIXED, 0, -1);
    else if (mode == EFFECT_BLEND_SUBTRACT)
        sceGuBlendFunc(GU_REVERSE_SUBTRACT, GU_SRC_ALPHA, GU_FIXED, 0, -1);
    else if (mode == EFFECT_BLEND_BY_COLOR)
        sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_OTHER_COLOR, 0, 0);
    unsigned cc = node->color[1] << 8 | node->color[0];
    cc |= node->color[3] << 24;
    cc |= node->color[2] << 16;
    EffectScreen_DrawDistortion(scr, size, cc, 0);
}

void Particle_UpdateBlurStub(Addr arg0)
{
}

int Particle_InitModelStub(Addr arg0, int arg1)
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
    if ((flags & EFFECT_HAS_POSITION) || (flags & EFFECT_HAS_ROTATION) || (flags & EFFECT_HAS_SCALE) ||
        (flags & EFFECT_HAS_MATRIX))
        hasOffset = 1;
    if (hasOffset)
        Mat4_TransformPoint(
            (float *)out, (const float *)out, (const float *)&((Effect *)EffectContext_GetEffect())->world);
}

struct ParticleMtx4 {
    float m[3][4];
    float t[4];
} __attribute__((aligned(16)));

unsigned char Particle_CheckVisible(Particle *particle, Emitter *emitter, float *outDepth)
{
    ParticleNode *matrix = (ParticleNode *)ParticlePool_GetMatrixOrNull(particle->node);
    unsigned char visible = 0;
    if (!(emitter->flags & EMITTER_FIRST_UPDATE)) {
        switch (emitter->kind) {
        case EMITTER_QUADS:
        case EMITTER_BURST:
        case EMITTER_DISTORTION:
            if (!(emitter->flags & EMITTER_ON_SCREEN))
                visible = Particle_CheckVisibleBillboard(particle, emitter, (ParticleMtx4 *)matrix, outDepth);
            else
                visible = Particle_CheckVisibleScreen(particle, emitter, (ParticleView *)matrix);
            break;
        case EMITTER_MODELS:
            if (!(emitter->flags & EMITTER_ON_SCREEN))
                visible = Particle_CheckVisibleModel(particle, emitter, &matrix->matrix);
            else
                visible = Particle_CheckVisibleScreen(particle, emitter, (ParticleView *)matrix);
            break;
        case EMITTER_POINTS:
            visible = Particle_CheckVisiblePoint(particle, emitter, matrix, outDepth);
            break;
        case EMITTER_TRAILS:
            visible = Particle_GetDepth((Addr)particle, emitter, (int *)matrix, outDepth);
            break;
        case EMITTER_LIGHTS:
        case EMITTER_FLARES:
            break;
        }
        particle->visible = visible & 0xFF;
    }
    return visible;
}

unsigned char Particle_CheckVisibleBillboard(
    Particle *particle, Emitter *emitter, ParticleMtx4 *matrix, float *outDepth)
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
    if ((emitter->flags & EMITTER_FADES_IN) || (emitter->flags & EMITTER_FADES_OUT)) {
        // Fades by the world Z; the other kinds use the Z seen from the camera.
        Emitter_ApplyDepthFade(emitter, matrix->t[2], &ctx->color[3]);
        if (ctx->color[3] == 0) {
            return 0;
        }
    }
    if (EffectContext_IsOutsideView(viewMatrix.t[0], viewMatrix.t[1], viewMatrix.t[2], ctx->radius)) {
        return 0;
    }
    if (emitter->flags2 & EMITTER_LIT) {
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
    Addr pack;
    void *model;
    particle->state |= PARTICLE_IS_MODEL;
    pack = (Addr)(((Effect *)EffectContext_GetEffect())->pack);
    model = particle->model = (void *)EffectPack_CloneModel(pack, particle->texture);
    if (model) {
        EffectModel_ClearVisible((EffectModel *)model);
        if (particle->previousTexture >= 0)
            particle->motionId = Particle_InitModelStub(pack, particle->texture);
    }
}

void Particle_PrepareDraw(Particle *particle)
{
    ParticleNode *matrix = (ParticleNode *)ParticlePool_GetMatrix(particle->node);
#ifdef CCC_BIG_ENDIAN
    Rgba color = ColorAnim_GetColor(particle->colorAnim, (Vec4View *)g_EffectRenderContext.color);
    matrix->color[0] = color.r;
    matrix->color[1] = color.g;
    matrix->color[2] = color.b;
    matrix->color[3] = color.a;
#else
    *(Rgba *)matrix->color = ColorAnim_GetColor(particle->colorAnim, (Vec4View *)g_EffectRenderContext.color);
#endif
    particle->visible = matrix->color[3] != 0;
    if (g_EffectRenderContext.needsMatrix || particle->visible)
        matrix->radius = Particle_BuildMatrix(particle, (Mat44A *)matrix, 0);
    if (g_EffectRenderContext.mode == EMITTER_MODELS && particle->model) {
        if (!particle->isNew)
            EffectModel_SetVisible((EffectModel *)particle->model, particle->visible);
        else
            EffectModel_SetVisible((EffectModel *)particle->model, 0);
    }
}

void Particle_GetAttachPos(Particle *particle, Vec3 *out, Emitter *emitter, Addr unused, int usePrevious)
{
    unsigned char mode = (unsigned int)(emitter->flags2 & EMITTER_FOLLOW_MASK) >> 1;
    Effect *effect;
    Vec3 pos;
    Addr skeleton;
    int attachKind;
    if (!mode) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        return;
    }
    effect = (Effect *)EffectContext_GetEffect();
    pos = usePrevious ? particle->previousPosition : particle->position;
    attachKind = PositionKeys_GetAttachKind((char *)AS_POINTER(emitter->positionKeys));
    switch (attachKind) {
    case ATTACH_PARENT_PARTICLE: {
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
    case ATTACH_MODEL:
        skeleton = effect->skeleton;
        if (skeleton) {
            if (mode == FOLLOW_POSITION) {
                Vec3 tmp;
                Model_GetPosition((Model *)skeleton, &tmp);
                Vfpu_Vec3Add(&pos, &tmp, &pos);
            } else if (mode == FOLLOW_ROTATION) {
                Mat4A tmp;
                Model_GetRotation((REF(char) *)skeleton, &tmp);
                Mat4_TransformPoint((float *)&pos, (const float *)&pos, (const float *)&tmp);
            }
        }
        break;
    default:
        if ((unsigned)attachKind >= ATTACH_BONE_FIRST && (unsigned)attachKind < ATTACH_BONE_END) {
            skeleton = effect->skeleton;
            if (skeleton) {
                if (mode == FOLLOW_POSITION) {
                    Vec3A tmp;
                    Bone_LoadPositionOrZero((Vec4 *)&tmp, (REF(Model) *)skeleton, attachKind - ATTACH_BONE_FIRST);
                    Vfpu_Vec3Add(&pos, (Vec3 *)&tmp, &pos);
                } else if (mode == FOLLOW_ROTATION) {
                    Mat4A tmp;
                    Bone_LoadRotation((float *)&tmp, (REF(Model) *)skeleton, attachKind - ATTACH_BONE_FIRST);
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
        EffectModel_SetSpeed(model, motionId, EffectTime_GetParticleStep());
    }
}
