#include "game/ref.h"
#include "game/addr.h"
#include "game/emitter.h"
#include "game/bone_funcs.h"
#include "game/bone_ref_funcs.h"
#include "game/color_keys_funcs.h"
#include "game/direction_keys_funcs.h"
#include "game/effect.h"
#include "game/effect_camera_funcs.h"
#include "game/effect_context_funcs.h"
#include "game/effect_heap_funcs.h"
#include "game/effect_pack_funcs.h"
#include "game/effect_render.h"
#include "game/effect_render_funcs.h"
#include "game/effect_render_globals.h"
#include "game/effect_screen_funcs.h"
#include "game/effect_time_funcs.h"
#include "game/effect_work.h"
#include "game/emitter_dir_anim_funcs.h"
#include "game/emitter_entry.h"
#include "game/emitter_funcs.h"
#include "game/emitter_pool_funcs.h"
#include "game/emitter_pos_anim_funcs.h"
#include "game/emitter_rate_anim_funcs.h"
#include "game/emitter_shape_anim_funcs.h"
#include "game/force_anim_globals.h"
#include "game/key_anim_funcs.h"
#include "game/libc_funcs.h"
#include "game/mat4_funcs.h"
#include "game/math_funcs.h"
#include "game/model_funcs.h"
#include "game/offset_keys_funcs.h"
#include "game/particle.h"
#include "game/particle_funcs.h"
#include "game/particle_list_funcs.h"
#include "game/particle_spawn.h"
#include "game/position_keys_funcs.h"
#include "game/psp_funcs.h"
#include "game/random_funcs.h"
#include "game/rotation_keys_funcs.h"
#include "game/shape_keys_funcs.h"
#include "game/texture_keys_funcs.h"
#include "game/uv_keys_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"
#include "game/force_inline.h"
#include "game/gu.h"
#ifdef CCC_PORT
#include "label.h"
#endif

extern "C" {
extern Mat4A g_EmitterRotation;
extern const Vec3 D_08A1F678;
extern const Vec3 D_08A1F684;
}

Mat4A *Emitter_BuildRotation(Emitter *emitter, void *rotation)
{
    Vec3 *rot = (Vec3 *)rotation;
    Vfpu_Mat4Identity(&g_EmitterRotation);
    // Same broken comparison as in Effect_UpdateFlags.
    if (!((-0.00001f < ((float *)rotation)[0] < 0.00001f) && (-0.00001f < ((float *)rotation)[1] < 0.00001f) &&
            (-0.00001f < ((float *)rotation)[2] < 0.00001f))) {
        if (((Vec3 *)rotation)->x != 0.0f && ((Vec3 *)rotation)->y == 0.0f && ((Vec3 *)rotation)->z == 0.0f) {
            sceVfpuMatrix4RotX(&g_EmitterRotation, &g_EmitterRotation, ((Vec3 *)rotation)->x);
            return &g_EmitterRotation;
        }
        if (((Vec3 *)rotation)->x == 0.0f && ((Vec3 *)rotation)->y != 0.0f && ((Vec3 *)rotation)->z == 0.0f) {
            sceVfpuMatrix4RotY(&g_EmitterRotation, &g_EmitterRotation, ((Vec3 *)rotation)->y);
            return &g_EmitterRotation;
        }
        if (((Vec3 *)rotation)->x == 0.0f && ((Vec3 *)rotation)->y == 0.0f && ((Vec3 *)rotation)->z != 0.0f) {
            sceVfpuMatrix4RotZ(&g_EmitterRotation, &g_EmitterRotation, ((Vec3 *)rotation)->z);
            return &g_EmitterRotation;
        }
        float z, y, x;
        x = emitter->shape.rotation.x;
        y = emitter->shape.rotation.y;
        z = emitter->shape.rotation.z;
        switch (emitter->rotationOrder) {
        case ROTATION_ORDER_XYZ: {
            Mat4A temp;
            Mat4_RotateLocalXYZ((Mat4 *)&temp, (Mat4 *)&g_EmitterRotation, x, y, z);
            break;
        }
        case ROTATION_ORDER_XZY: {
            Mat4A temp;
            Mat4_RotateLocalXZY((Mat4 *)&temp, (Mat4 *)&g_EmitterRotation, x, y, z);
            break;
        }
        case ROTATION_ORDER_YXZ: {
            Mat4A temp;
            Mat4_RotateLocalYXZ((Mat4 *)&temp, (Mat4 *)&g_EmitterRotation, x, y, z);
            break;
        }
        case ROTATION_ORDER_YZX: {
            Mat4A temp;
            Mat4_RotateLocalYZX((Mat4 *)&temp, (Mat4 *)&g_EmitterRotation, x, y, z);
            break;
        }
        case ROTATION_ORDER_ZXY: {
            Mat4A temp;
            Mat4_RotateLocalZXY((Mat4 *)&temp, (Mat4 *)&g_EmitterRotation, x, y, z);
            break;
        }
        case ROTATION_ORDER_ZYX: {
            Mat4A temp;
            Mat4_RotateLocalZYX((Mat4 *)&temp, (Mat4 *)&g_EmitterRotation, x, y, z);
            break;
        }
        }
    }
    return &g_EmitterRotation;
}

void Emitter_UpdateSpawn(Emitter *emitter)
{
    if (KeyAnim_IsConstant((KeyAnim *)&emitter->rate) && emitter->rate.count == 0) {
        emitter->flags &= ~EMITTER_ENDLESS;
    } else if (emitter->parentEmitter >= 0) {
        Emitter_SpawnFromParent(emitter);
    } else {
        Emitter_SpawnParticles(emitter);
    }
}

void Emitter_UpdateParticles(Emitter *emitter)
{
    Particle *particle;
    ParticleList *list = &emitter->particles;

    particle = ParticleList_First(list);
    if (particle != 0) {
        do {
            Particle_Update(particle, emitter);
            if (particle->state & PARTICLE_DEAD) {
                ParticleList_RemoveCurrent((ParticleListView *)list);
            }
            particle = ParticleList_Next(list);
        } while (particle != 0);
    }
}

void Emitter_DrawByKind(Emitter *emitter, Addr pack)
{
    switch (emitter->kind) {
    case EMITTER_BURST:
        Emitter_DrawKind4((Addr)emitter, pack);
        break;
    case EMITTER_DISTORTION:
        Emitter_DrawKind6((Addr)emitter, pack);
        break;
    case EMITTER_FLARES:
        Emitter_DrawFlares(emitter, (void *)pack);
        break;
    case EMITTER_BLUR:
        Emitter_DrawBlur((Addr)emitter, pack);
        break;
    case EMITTER_ZOOM:
        Emitter_DrawKind9((Addr)emitter, pack);
        break;
    }
}

void Emitter_BuildQuads(Emitter *emitter)
{
    unsigned short i = 0;
    struct Particle *particle;
    if (emitter->quads) {
        EffectHeap_Free(emitter->quads);
        emitter->quads = 0;
    }
    emitter->quads = EffectHeap_New(emitter->quadCount * 0x60);
    for (particle = ParticleList_First(&emitter->particles); particle;
        particle = ParticleList_Next(&emitter->particles)) {
        if (particle->flags & PARTICLE_VISIBLE) {
            Particle_BuildQuad(particle, emitter, i * 4);
            i++;
        }
    }
}

void Emitter_Clear(Emitter *emitter)
{
    sceVfpuMemset((unsigned char *)emitter, 0, sizeof(Emitter));
    emitter->id = -1;
    emitter->parentEmitter = -1;
    emitter->rotationOrder = ROTATION_ORDER_YXZ;
    emitter->textureWrap = 1;
    emitter->textureWrap2 = 1;
    ParticleList_Init(&emitter->particles);
}

int Emitter_HasParticle(Addr emitter, short node)
{
    ParticleList *list;
    Particle *particle;

    if (node >= 0) {
        list = &((Emitter *)emitter)->particles;
        particle = ParticleList_First(list);
        if (particle != 0) {
            do {
                if (node == particle->node) {
                    return 1;
                }
                particle = ParticleList_Next(list);
            } while (particle != 0);
        }
    }
    return 0;
}

void Emitter_ApplyDepthFade(Emitter *emitter, float depth, unsigned char *alpha)
{
    signed char flags = emitter->flags;
    if ((flags & EMITTER_FADES_IN) && depth <= 0.0f && depth > emitter->fadeInStart) {
        float fade = 1.0f - (depth - emitter->fadeInStart) * emitter->fadeInRate;
        if (fade <= 0.0f)
            fade = 0.0f;
        *alpha = *alpha * fade;
    } else if ((flags & EMITTER_FADES_OUT) && depth < emitter->fadeOutEnd) {
        float fade = 1.0f - (emitter->fadeOutEnd - depth) * emitter->fadeOutRate;
        if (fade <= 0.0f)
            fade = 0.0f;
        *alpha = *alpha * fade;
    }
}

void Emitter_Update(Emitter *emitter, float dt)
{
    Effect *effect;
    if (emitter) {
        if (!(emitter->time < emitter->startTime) || emitter->parentEmitter >= 0) {
            effect = (Effect *)EffectContext_GetEffect();
            EffectTime_SetStep(dt);
            EffectTime_SetKind(emitter->kind);
            EffectTime_SetTag(effect->tag);
            if (emitter->parentEmitter >= 0 || (emitter->flags & EMITTER_ENDLESS) ||
                (emitter->flags & EMITTER_FIRST_UPDATE) || emitter->time < emitter->endTime ||
                !(emitter->flags2 & EMITTER_HAS_SPAWNED)) {
                Emitter_UpdateSpawn(emitter);
                Emitter_UpdateParticles(emitter);
                Emitter_PrepareDraw(emitter, effect->pack);
                Emitter_BuildQuads(emitter);
            } else if (emitter->particles.count == 0) {
                emitter->flags |= EMITTER_FINISHED;
            } else {
                Emitter_UpdateParticles(emitter);
                Emitter_PrepareDraw(emitter, effect->pack);
                Emitter_BuildQuads(emitter);
            }
        }
        emitter->time += dt;
    }
}

void Emitter_SetBlend(Emitter *emitter)
{
    int one = 1;
    int blend;
    if (g_EffectLastKind != emitter->kind) {
        if (!emitter->kind) {
            EffectRender_ResetColor();
        }
        g_EffectLastKind = emitter->kind;
    }
    blend = ColorKeys_GetBlend(emitter->colorKeys);
    if (blend != g_EffectLastBlend) {
        if (blend == EFFECT_BLEND_ALPHA) {
            sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
        } else if (blend == one) {
            sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_FIXED, 0, -1);
        } else if (blend == EFFECT_BLEND_SUBTRACT) {
            sceGuBlendFunc(GU_REVERSE_SUBTRACT, GU_SRC_ALPHA, GU_FIXED, 0, -1);
        } else if (blend == EFFECT_BLEND_BY_COLOR) {
            sceGuBlendFunc(GU_SUBTRACT, GU_SRC_ALPHA, GU_OTHER_COLOR, 0, 0);
        }
        g_EffectLastBlend = blend;
    }
    EffectRender_ResetDepth();
    EffectRender_ResetTexCount();
    sceGuDepthMask(1);
}

void Emitter_Draw(Emitter *emitter, Addr pack)
{
    Emitter_SetBlend(emitter);
    if (emitter->flags & EMITTER_ON_SCREEN)
        EffectRender_Begin2D();
    else
        EffectRender_Begin3D();
    if (PositionKeys_GetAttachKind((char *)AS_POINTER(emitter->positionKeys)) == ATTACH_CAMERA_ON_TOP)
        sceGuSetStatus(GU_DEPTH_TEST, 0);
    if (emitter->kind) {
        void *particle;
        for (particle = ParticleList_First(&emitter->particles); particle;
            particle = ParticleList_Next(&emitter->particles)) {
#ifdef CCC_PORT
            Label_Shapes(particle, ((Particle *)particle)->flags & PARTICLE_NEW);
#endif
            Particle_Draw((Particle *)particle, emitter, pack);
        }
#ifdef CCC_PORT
        Label_Shapes(0, 0);
#endif
    } else
        Emitter_DrawBatch(emitter, (void *)pack);
    Emitter_DrawByKind(emitter, pack);
}

void Emitter_DrawScreenParticles(Addr emitter, Addr pack)
{
    ParticleList *list;
    Particle *particle;

    list = &((Emitter *)emitter)->particles;
    particle = ParticleList_First(list);
    if (particle != 0) {
        do {
            Particle_DrawScreen(particle, (Emitter *)emitter, pack);
            particle = ParticleList_Next(list);
        } while (particle != 0);
    }
}

float Emitter_GetMaxLife(Emitter *emitter)
{
    float maxLife = 0.0f;
    if (emitter) {
        void *list = ((char *)&emitter->particles);
        Particle *particle;
        for (particle = ParticleList_First((ParticleList *)list); particle;
            particle = ParticleList_Next((ParticleList *)list)) {
            if (!(particle->life <= maxLife))
                maxLife = particle->life;
        }
    }
    return maxLife;
}

static __inline unsigned char Mode(Emitter *emitter)
{
    return ((unsigned)(emitter->flags2 & EMITTER_FOLLOW_MASK)) >> 1;
}

FORCE_INLINE void SetSpawnOrigin(Vec3 *out, Vec3 *outOrigin, Vec3 *basePos)
{
    if (outOrigin) {
        if (basePos->x != out->x || basePos->y != out->y || basePos->z != out->z)
            Vfpu_Vec3Sub(outOrigin, out, basePos);
        else
            *outOrigin = *out;
    }
}

FORCE_INLINE void AttachToBone(Effect *effect, Emitter *emitter, Vec3 *out, Vec3 *basePos, unsigned attachKind)
{
    if (attachKind >= ATTACH_BONE_FIRST && attachKind < ATTACH_BONE_END) {
        if (BoneRef_IsValid((REF(Model) *)AS_POINTER(effect->skeleton)) && !(emitter->flags2 & EMITTER_FOLLOW_MASK)) {
            Vec3 tmp;
            Bone_LoadPositionOrZero(
                (Vec4 *)&tmp, (REF(Model) *)((void *)AS_POINTER(effect->skeleton)), attachKind - ATTACH_BONE_FIRST);
            Vfpu_Vec3Add(out, &tmp, basePos);
        } else {
            *out = *basePos;
        }
    } else {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
    }
}

FORCE_INLINE void AttachToModelXz(Effect *effect, Emitter *emitter, Vec3 *out, Vec3 *basePos)
{
    if (effect->skeleton && !(emitter->flags2 & EMITTER_FOLLOW_MASK)) {
        Vec3 tmp;
        Model_GetPosition((Model *)AS_POINTER(effect->skeleton), &tmp);
        out->x = basePos->x + tmp.x;
        out->y = basePos->y;
        out->z = basePos->z + tmp.z;
    } else {
        *out = *basePos;
    }
}

FORCE_INLINE void AttachToModel(Effect *effect, Emitter *emitter, Vec3 *out, Vec3 *basePos)
{
    if (effect->skeleton && !(emitter->flags2 & EMITTER_FOLLOW_MASK)) {
        Vec3 tmp;
        Model_GetPosition((Model *)AS_POINTER(effect->skeleton), &tmp);
        Vfpu_Vec3Add(out, &tmp, basePos);
    } else {
        *out = *basePos;
    }
}

FORCE_INLINE void AttachToCamera(Emitter *emitter, Vec3 *out, Vec3 *basePos)
{
    int k = emitter->flags2 & EMITTER_FOLLOW_MASK;
    if (k == 0) {
        Mat4A a, b, c;
        Vec3 v;
        Vfpu_Mat4Identity(&b);
        Vfpu_Mat4Identity(&a);
        EffectCamera_GetBasis((Mat44 *)&a);
        EffectCamera_GetEye(&v);
        sceVfpuMatrix4RotY(&b, &b, Math_DegToRad(180.0f));
        Vfpu_Mat4Mul(&c, &a, &b);
        Mat4_TransformDir((float *)out, (const float *)basePos, (const float *)&c);
        Vfpu_Vec3Add(out, &v, out);
    } else if (k == EMITTER_FOLLOWS_POSITION) {
        Mat4A a, b, c;
        Vfpu_Mat4Identity(&b);
        Vfpu_Mat4Identity(&a);
        EffectCamera_GetBasis((Mat44 *)&a);
        sceVfpuMatrix4RotY(&b, &b, Math_DegToRad(180.0f));
        Vfpu_Mat4Mul(&c, &a, &b);
        Mat4_TransformDir((float *)out, (const float *)basePos, (const float *)&c);
    } else {
        *out = *basePos;
    }
}

FORCE_INLINE void AttachToCameraXz(Vec3 *out, Vec3 *basePos)
{
    Mat4A a;
    Vec3 v;
    EffectCamera_GetBasis((Mat44 *)&a);
    EffectCamera_GetEye(&v);
    out->x = basePos->x;
    out->y = 0.0f;
    out->z = basePos->z;
    Mat4_TransformDir((float *)out, (const float *)out, (const float *)&a);
    out->x += v.x;
    out->y = basePos->y;
    out->z += v.z;
}

void Emitter_GetSpawnBase(Emitter *emitter, Vec3 *out, Vec3 *outOrigin, Particle *particle, Vec3 *basePos)
{
    Effect *effect = (Effect *)EffectContext_GetEffect();
    unsigned attachKind = PositionKeys_GetAttachKind((char *)AS_POINTER(emitter->positionKeys));
    switch (attachKind) {
    case ATTACH_WORLD:
    case ATTACH_PROJECTED:
        *out = *basePos;
        break;
    case ATTACH_PARENT_PARTICLE:
        if (particle && !(emitter->flags2 & EMITTER_FOLLOW_MASK)) {
            Vec3 tmp;
            if (Mode((Emitter *)EmitterPool_GetParent(emitter->id))) {
                Particle_GetAttachPos(particle, &tmp, emitter, (Addr)effect->pack, emitter->rate.interval <= 0.0f);
            } else {
                Vec3 *chosen = !(emitter->rate.interval <= 0.0f) ? &particle->position : &particle->previousPosition;
                tmp = *chosen;
            }
            Vfpu_Vec3Add(out, &tmp, basePos);
        } else {
            *out = *basePos;
        }
        break;
    case ATTACH_SCREEN_CENTER:
        out->x = basePos->x + 240.0f;
        out->y = basePos->y + 136.0f;
        out->z = basePos->z;
        break;
    case ATTACH_CAMERA_XZ: {
        AttachToCameraXz(out, basePos);
        break;
    }
    case ATTACH_CAMERA:
    case ATTACH_CAMERA_ON_TOP: {
        AttachToCamera(emitter, out, basePos);
    } break;
    case ATTACH_MODEL:
        AttachToModel(effect, emitter, out, basePos);
        break;
    case ATTACH_MODEL_XZ:
        AttachToModelXz(effect, emitter, out, basePos);
        break;
    default:
        AttachToBone(effect, emitter, out, basePos, attachKind);
        break;
    }
    SetSpawnOrigin(out, outOrigin, basePos);
}

void Emitter_GetSpawnOffset(Emitter *emitter, Mat4A *out, Particle *particle, Vec3 *size, Mat4A *rotation)
{
    Effect *effect = (Effect *)EffectContext_GetEffect();
    int attachKind;
    switch (ShapeKeys_GetShape((char *)AS_POINTER(emitter->shapeKeys))) {
    case EMITTER_SHAPE_BALL:
        Random_VecOnSphere(out, Random_Float01() * *((float *)size));
        break;
    case EMITTER_SHAPE_SPHERE:
        Random_VecOnSphere(out, *((float *)size));
        break;
    case EMITTER_SHAPE_BOX:
        Random_VecInBox(out, (Vec3 *)((float *)size));
        break;
    case EMITTER_SHAPE_CIRCLE:
        Random_VecOnCircle((Vec3 *)out, (float *)size);
        break;
    case EMITTER_SHAPE_ELLIPSOID:
        Random_VecInSphere((Vec3 *)out, (float *)size);
        break;
    }
    if (ShapeKeys_IsAttachRotated((char *)AS_POINTER(emitter->shapeKeys))) {
        attachKind = PositionKeys_GetAttachKind((char *)AS_POINTER(emitter->positionKeys));
        switch (attachKind) {
        case ATTACH_PARENT_PARTICLE:
            if (particle) {
                sceVfpuMatrix4Rot(rotation, rotation, &particle->rotation);
                Mat4_TransformDir((float *)out, (const float *)out, (const float *)rotation);
            }
            break;
        case ATTACH_MODEL:
        case ATTACH_MODEL_XZ:
            if (effect->skeleton)
                Mat4_TransformDir((float *)out, (const float *)out, (const float *)rotation);
            break;
        default:
            if ((unsigned int)attachKind >= ATTACH_BONE_FIRST && (unsigned int)attachKind < ATTACH_BONE_END &&
                effect->skeleton) {
                Mat4A t;
                Bone_LoadRotation(
                    (float *)&t, (REF(Model) *)((void *)AS_POINTER(effect->skeleton)), attachKind - ATTACH_BONE_FIRST);
                Mat4_TransformDir((float *)out, (const float *)out, (const float *)&t);
            }
            break;
        }
    }
    if (rotation)
        Mat4_TransformDir((float *)out, (const float *)out, (const float *)rotation);
}

void Emitter_GetSpawnDirection(Emitter *emitter, Vec3 *out, Mat4A *rotation, Vec3 *dir, Vec3 *pos, Vec3 *origin,
    float spreadAngle, float spreadRandom)
{
    Mat4A t;
    Effect *effect = (Effect *)EffectContext_GetEffect();
    int kind = DirectionKeys_GetAttachKind((char *)AS_POINTER(emitter->directionKeys));
    int mode = DirectionKeys_GetMode((char *)AS_POINTER(emitter->directionKeys));
    Vfpu_Mat4Identity(&t);
    switch (kind) {
    case ATTACH_WORLD:
    case ATTACH_SCREEN_CENTER:
    case ATTACH_PROJECTED:
        *out = *dir;
        break;
    case ATTACH_PARENT_PARTICLE:
        if (rotation && (emitter->flags2 & EMITTER_FOLLOW_MASK) == EMITTER_FOLLOWS_ROTATION) {
            Mat4_TransformDir((float *)out, (const float *)dir, (const float *)rotation);
        } else {
            *out = *dir;
        }
        break;
    case ATTACH_MODEL:
    case ATTACH_MODEL_XZ: {
        void *skeleton = (void *)AS_POINTER(effect->skeleton);
        if (skeleton && (emitter->flags2 & EMITTER_FOLLOW_MASK) != EMITTER_FOLLOWS_ROTATION) {
            Mat4A u;
            Model_GetRotation((REF(char) *)skeleton, &u);
            Mat4_TransformDir((float *)out, (const float *)dir, (const float *)&u);
        } else {
            *out = *dir;
        }
        break;
    }
    case ATTACH_CAMERA:
    case ATTACH_CAMERA_ON_TOP: {
        Mat4A u;
        EffectCamera_GetView(&u);
        Vfpu_Mat4InverseRigid(&u, &u);
        Mat4_TransformDir((float *)out, (const float *)dir, (const float *)&u);
        break;
    }
    default:
        if ((unsigned int)kind >= ATTACH_BONE_FIRST && (unsigned int)kind < ATTACH_BONE_END) {
            void *skeleton = (void *)AS_POINTER(effect->skeleton);
            if (skeleton && (emitter->flags2 & EMITTER_FOLLOW_MASK) != EMITTER_FOLLOWS_ROTATION) {
                Mat4A u;
                Bone_LoadRotation((float *)&u, (REF(Model) *)skeleton, kind - ATTACH_BONE_FIRST);
                Mat4_TransformDir((float *)out, (const float *)dir, (const float *)&u);
            } else {
                *out = *dir;
            }
        } else {
            out->x = 0.0f;
            out->y = 0.0f;
            out->z = 0.0f;
        }
        break;
    }
    if (mode == EMITTER_DIRECTION_FIXED) {
    } else if (mode == EMITTER_DIRECTION_INWARD) {
        out->x = origin->x - pos->x;
        out->y = origin->y - pos->y;
        out->z = origin->z - pos->z;
        Vfpu_Vec3Normalize(out, out);
    } else if (mode == EMITTER_DIRECTION_OUTWARD) {
        out->x = pos->x - origin->x;
        out->y = pos->y - origin->y;
        out->z = pos->z - origin->z;
        Vfpu_Vec3Normalize(out, out);
        ;
    }
    if (spreadAngle != 0.0f || spreadRandom != 0.0f) {
        Vec3 axis;
        float sign = Random_Sign();
        spreadAngle = sign * (spreadAngle + Random_Float01() * spreadRandom);
        if (spreadAngle != 0.0f) {
            if (Vfpu_Fabsf(Vfpu_Vec3Dot(&D_08A1F678, out)) < 0.9999f)
                Vfpu_Vec3Cross(&axis, &D_08A1F678, out);
            else
                Vfpu_Vec3Cross(&axis, &D_08A1F684, out);
            if (out->x != 0.0f || out->y != 0.0f || out->z != 0.0f) {
                Mat4_FromAxisAngle((Mat4 *)&t, &t, (Vec4 *)out, Random_FloatSigned() * D_08A1F750);
                Mat4_TransformDir((float *)&axis, (const float *)&axis, (const float *)&t);
                Mat4_FromAxisAngle((Mat4 *)&t, &t, (Vec4 *)&axis, Math_DegToRad(spreadAngle));
                Mat4_TransformDir((float *)out, (const float *)out, (const float *)&t);
            }
        }
    }
}

typedef struct M4 M4;

void Emitter_SpawnParticles(Emitter *emitter)
{
    ParticleSpawn spawn;
    Vec3 pos;
    Vec3 a;
    Vec3 b;
    Vec3 basePos;
    Vec3 c;
    float dt;
    int isFirst;
    int i;
    float elapsed;
    if (!emitter)
        return;
    dt = emitter->time - emitter->lastSpawnTime;
    isFirst = emitter->flags & EMITTER_FIRST_UPDATE;
    if (isFirst) {
        emitter->flags &= ~EMITTER_FIRST_UPDATE;
    } else {
        EmitterPosAnim_Update(&emitter->position, emitter->positionKeys);
        EmitterShapeAnim_Update(&emitter->shape, emitter->shapeKeys);
        EmitterDirAnim_Update(&emitter->direction, emitter->directionKeys);
        EmitterRateAnim_Update(&emitter->rate, emitter->rateKeys);
    }
    if (emitter->rate.count == 0)
        return;
    if (!isFirst && dt < emitter->rate.interval)
        return;
    {
        float timeStep, interval, f0, f1;
        M4 *m;
        sceVfpuMemset((unsigned char *)&spawn, 0, sizeof(ParticleSpawn));
        timeStep = EffectTime_GetStep();
        m = (M4 *)Emitter_BuildRotation(emitter, &emitter->shape.rotation);
        spawn.emitter = emitter;
        spawn.time = emitter->time;
        spawn.parent = -1;
        spawn.index = emitter->index;
        interval = emitter->rate.interval * timeStep;
        Emitter_GetSpawnBase(emitter, &pos, &spawn.origin, 0, &emitter->position.position);
        a = emitter->shape.size;
        b = emitter->direction.direction;
        f0 = emitter->direction.spreadAngle;
        f1 = emitter->direction.spreadRandom;
        for (elapsed = 0.0f; elapsed < timeStep; elapsed += interval) {
            if (!isFirst) {
                if (!(emitter->flags & EMITTER_ENDLESS) && !(emitter->time + elapsed < emitter->endTime))
                    break;
            } else {
                if (!(emitter->flags & EMITTER_ENDLESS) && !(emitter->time + elapsed < emitter->endTime) &&
                    elapsed != 0.0f)
                    break;
            }
            if (isFirst)
                basePos = pos;
            else
                Vfpu_Vec3Lerp(&basePos, &emitter->lastPosition, &pos, 1.0f - elapsed / timeStep);
            for (i = 0; i < emitter->rate.count; i++) {
                Emitter_GetSpawnOffset(emitter, (Mat4A *)&c, 0, &a, (Mat4A *)m);
                Vfpu_Vec3Add(&spawn.position, &basePos, &c);
                Emitter_GetSpawnDirection(emitter, &spawn.velocity, 0, &b, &spawn.position, &pos, f0, f1);
                if (emitter->flags & EMITTER_ON_SCREEN) {
                    spawn.origin.z = 0.0f;
                    spawn.position.z = 0.0f;
                    spawn.velocity.z = 0.0f;
                }
                ParticleList_Spawn(&emitter->particles, &spawn);
            }
        }
    }
    emitter->lastPosition = pos;
    emitter->lastSpawnTime = emitter->time;
}

static __inline float Get(Particle *particle, unsigned char i)
{
    return particle->spawnTimes[i];
}

static __inline void Set(Particle *particle, unsigned char i, float v)
{
    particle->spawnTimes[i] = v;
}

void Emitter_SpawnFromParent(Emitter *emitter)
{
    Emitter *parent;
    M4 *rotation;
    ParticleSpawn spawn;
    void *parentList;
    float sinceStart;
    int index;
    unsigned isFirst;
    float d2;
    float timeStep, interval;
    sceVfpuMemset((unsigned char *)&spawn, 0, sizeof(ParticleSpawn));
    float ja;
    Particle *particle;
    index = 0;
    parent = (Emitter *)EmitterPool_GetParent(emitter->id);
    parentList = &parent->particles;
    spawn.emitter = emitter;
    spawn.time = emitter->time;
    spawn.index = emitter->index;
    timeStep = EffectTime_GetStep();
    // Not scaled by the time step, unlike in Emitter_SpawnParticles.
    interval = emitter->rate.interval;
    rotation = (M4 *)Emitter_BuildRotation(emitter, &emitter->shape.rotation);
    for (particle = ParticleList_First((ParticleList *)parentList); particle;
        particle = ParticleList_Next((ParticleList *)parentList)) {
        float va;
        float c2;
        float last = Get(particle, parent->index);
        va = parent->time - timeStep;
        c2 = va - last;
        if (c2 < emitter->startTime || (!(c2 < emitter->endTime) && !((unsigned)emitter->flags & EMITTER_ENDLESS))) {
            if (c2 < emitter->startTime || (emitter->flags2 & EMITTER_HAS_SPAWNED))
                continue;
        }
        if (emitter->rate.interval > 0.0f) {
            Vec3 pos;
            float ax;
            Vec3 rel;
            isFirst = 0;
            float prev = Get(particle, emitter->index);
            sinceStart = c2 - emitter->startTime;
            d2 = prev;
            if (sinceStart < timeStep)
                isFirst = 1;
            ja = va - d2;
            if (!isFirst && ja < emitter->rate.interval)
                continue;
            spawn.parent = particle->node;
            Emitter_GetSpawnBase(emitter, &pos, &spawn.origin, particle, &emitter->position.position);
            for (ax = 0.0f; ax < timeStep; ax += interval) {
                if (!(emitter->flags & EMITTER_ENDLESS) && !(emitter->time + ax < emitter->endTime) && ax != 0.0f) {
                    if (emitter->flags2 & EMITTER_HAS_SPAWNED)
                        break;
                }
                for (index = 0; index < emitter->rate.count; index = index + 1) {
                    Emitter_GetSpawnOffset(emitter, (Mat4A *)&rel, particle, &emitter->shape.size, (Mat4A *)rotation);
                    Vfpu_Vec3Add(&spawn.position, &pos, &rel);
                    Emitter_GetSpawnDirection(emitter, &spawn.velocity, (Mat4A *)particle,
                        &emitter->direction.direction, &spawn.position, &spawn.position, emitter->direction.spreadAngle,
                        emitter->direction.spreadRandom);
                    if (emitter->flags & EMITTER_ON_SCREEN) {
                        spawn.origin.z = 0.0f;
                        spawn.position.z = 0.0f;
                        spawn.velocity.z = 0.0f;
                    }
                    ParticleList_Spawn(&emitter->particles, &spawn);
                }
            }
            Set(particle, emitter->index, va);
        } else if (PARTICLE_SPAWNS_CHILDREN & particle->state) {
            spawn.parent = particle->node;
            Vec3 pos;
            Emitter_GetSpawnBase(emitter, &pos, &spawn.origin, particle, &emitter->position.position);
            Vec3 rel;
            for (index = 0; emitter->rate.count > index; ++index) {
                Emitter_GetSpawnOffset(emitter, (Mat4A *)&rel, particle, &emitter->shape.size, (Mat4A *)rotation);
                Vfpu_Vec3Add(&spawn.position, &pos, &rel);
                Emitter_GetSpawnDirection(emitter, &spawn.velocity, (Mat4A *)particle, &emitter->direction.direction,
                    &spawn.position, &spawn.position, emitter->direction.spreadAngle, emitter->direction.spreadRandom);
                if (emitter->flags & EMITTER_ON_SCREEN) {
                    spawn.origin.z = 0.0f;
                    spawn.position.z = 0.0f;
                    spawn.velocity.z = 0.0f;
                }
                ParticleList_Spawn(&emitter->particles, &spawn);
            }
        }
    }
}

typedef struct EmitterData {
    unsigned short particleLife, timeScaleRandom;
    float gravity;
    unsigned short kind, positionOffset, shapeOffset, directionOffset, rateOffset, textureOffset, scaleOffset,
        speedOffset, colorOffset, rotationOffset, forceOffset, offsetOffset;
} EmitterData;

static __inline char *OffsetOrNull(char *b, int o)
{
    char *r = 0;
    if (o)
        r = b + o;
    return r;
}

static __inline unsigned char IsAttachedToScreen(Emitter *emitter)
{
    return (unsigned)PositionKeys_GetAttachKind((char *)AS_POINTER(emitter->positionKeys)) >= ATTACH_SCREEN_CENTER &&
           (unsigned)PositionKeys_GetAttachKind((char *)AS_POINTER(emitter->positionKeys)) < ATTACH_CAMERA_XZ;
}

int Emitter_Setup(Emitter *emitter, char *base, EmitterEntry *entry, short parentEmitter, unsigned char index, int flag)
{
    EmitterData *data;
    char *p;
    int ret = 1;
    if (entry->dataOffset) {
        data = (EmitterData *)(base + entry->dataOffset);
        if (data->kind != EMITTER_LIGHTS || ((Effect *)EffectContext_GetEffect())->lights) {
            emitter->startTime = entry->startTime;
            emitter->endTime = entry->endTime;
            emitter->lastSpawnTime = 0.0f;
            emitter->parentEmitter = parentEmitter;
            ret = 1;
            emitter->priority = entry->priority;
            if (entry->fC > 0)
                emitter->fC0 = sqrtf(entry->fC * 0.01f);
            else
                emitter->fC0 = entry->fC;
            emitter->index = index;
            emitter->particleLife = data->particleLife;
            emitter->timeScaleRandom = data->timeScaleRandom;
            emitter->gravity = data->gravity * 0.01f;
            emitter->kind = data->kind;
            p = data->positionOffset ? base + data->positionOffset : 0;
            emitter->positionKeys = (Addr)p;
            p = data->shapeOffset ? base + data->shapeOffset : 0;
            emitter->shapeKeys = (Addr)p;
            p = data->directionOffset ? base + data->directionOffset : 0;
            emitter->directionKeys = (Addr)p;
            p = data->rateOffset ? base + data->rateOffset : 0;
            emitter->rateKeys = (Addr)p;
            p = data->textureOffset ? base + data->textureOffset : 0;
            emitter->textureKeys = p;
            p = data->scaleOffset ? base + data->scaleOffset : 0;
            emitter->scaleKeys = p;
            p = data->speedOffset ? base + data->speedOffset : 0;
            emitter->speedKeys = p;
            p = data->colorOffset ? base + data->colorOffset : 0;
            emitter->colorKeys = p;
            p = data->forceOffset ? base + data->forceOffset : 0;
            emitter->forceKeys = p;
            if (emitter->kind != EMITTER_POINTS) {
                emitter->rotationKeys = OffsetOrNull(base, data->rotationOffset);
                emitter->offsetKeys = OffsetOrNull(base, data->offsetOffset);
                if (emitter->textureKeys) {
                    p = 0;
                    if (TextureKeys_GetUvOffset((char *)emitter->textureKeys))
                        p = base + TextureKeys_GetUvOffset((char *)emitter->textureKeys);
                    emitter->uvKeys = p;
                    p = 0;
                    if (TextureKeys_GetUvOffset2((char *)emitter->textureKeys))
                        p = base + TextureKeys_GetUvOffset2((char *)emitter->textureKeys);
                    emitter->uvKeys2 = p;
                    emitter->textureWrap = emitter->uvKeys ? UvKeys_GetWrap((char *)emitter->uvKeys) : 1;
                    emitter->textureWrap2 = emitter->uvKeys2 ? UvKeys_GetWrap((char *)emitter->uvKeys2) : 1;
                } else {
                    emitter->textureWrap = ret;
                    emitter->textureWrap2 = ret;
                }
            }
            emitter->rotationOrder = ShapeKeys_GetRotationOrder((char *)AS_POINTER(emitter->shapeKeys));
            EmitterPosAnim_Init(&emitter->position, emitter->positionKeys);
            EmitterShapeAnim_Init(&emitter->shape, emitter->shapeKeys);
            EmitterDirAnim_Init(&emitter->direction, emitter->directionKeys);
            EmitterRateAnim_Init(&emitter->rate, emitter->rateKeys);
            emitter->depthFade = (Vec4 *)(entry->depthFadeOffset ? base + entry->depthFadeOffset : 0);
            if (emitter->depthFade && emitter->kind != EMITTER_DISTORTION) {
                emitter->fadeInStart = emitter->depthFade->x;
                emitter->fadeInRate = emitter->depthFade->y;
                emitter->fadeOutEnd = emitter->depthFade->z;
                emitter->fadeOutRate = emitter->depthFade->w;
            } else {
                emitter->fadeInRate = -1.0f;
                emitter->fadeOutRate = -1.0f;
            }
            emitter->flags16 = 0;
            emitter->firstUpdate = 1;
            emitter->endless = (unsigned char)(entry->endTime == 0);
            emitter->onScreen = IsAttachedToScreen(emitter);
            emitter->flag5 = (unsigned char)entry->f9;
            emitter->fadesIn = (unsigned char)(emitter->fadeInRate <= 0.0f ? 0 : 1);
            emitter->fadesOut = (unsigned char)(emitter->fadeOutRate <= 0.0f ? 0 : 1);
            emitter->lit = flag;
            emitter->followMode = (unsigned char)entry->followMode;
            emitter->blendMode = (unsigned char)entry->blendMode;
            if (emitter->onScreen)
                emitter->gravity = -emitter->gravity;
            return ret;
        }
    }
    return 0;
}

#ifdef CCC_PORT
// One command for each quad, in the order of Emitter_BuildQuads, so that each can have its name.
static void DrawQuads(Emitter *emitter, char *verts)
{
    Particle *particle;
    int i = 0;
    for (particle = ParticleList_First(&emitter->particles); particle && i < emitter->quadCount;
        particle = ParticleList_Next(&emitter->particles)) {
        if (!(particle->flags & PARTICLE_VISIBLE))
            continue;
        Label_Shapes(particle, particle->flags & PARTICLE_NEW);
        sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)GU_VERTEX_TEXTURED, 4, 0, verts + i++ * 0x60);
    }
    Label_Shapes(0, 0);
}

#define DRAW_QUADS(emitter, count, verts) DrawQuads(emitter, (char *)(verts))
#else
#define DRAW_QUADS(emitter, count, verts)                                                                              \
    sceGuDrawArrayN(GU_TRIANGLE_STRIP, (void *)GU_VERTEX_TEXTURED, 4, count, 0, verts)
#endif

void Emitter_DrawBatch(Emitter *emitter, void *pack)
{
    Mat4 m;
    int quadCount;
    int size;
    void *verts;
    Particle *particle = ParticleList_First((ParticleList *)((int *)&emitter->particles));
    quadCount = emitter->quadCount;
    sceGuTexOffset(0.0f, 0.0f);
    Vfpu_Mat4Identity(&m);
    sceGuSetMatrix(GU_MATRIX_WORLD, &m);
    size = quadCount * 0x60;
    if (particle->texture >= 0)
        EffectPack_BindTexture((EffectPack *)pack, particle->texture, 0, emitter->textureWrap);
    EffectRender_SetDepthTest(particle, KeyAnim_IsFlag4((KeyAnim *)&particle->textureAnim));
    if (particle->texture >= 0) {
        verts = sceGuGetMemory(size);
        sceVfpuMemcpy((unsigned int *)verts, (const unsigned int *)emitter->quads, size);
        sceGuEnable(GU_TEXTURE);
        DRAW_QUADS(emitter, quadCount, verts);
        sceGuDisable(GU_TEXTURE);
    } else {
        verts = sceGuGetMemory(size);
        sceVfpuMemcpy((unsigned int *)verts, (const unsigned int *)emitter->quads, size);
        DRAW_QUADS(emitter, quadCount, verts);
    }
    for (particle = ParticleList_First((ParticleList *)((int *)&emitter->particles)); particle;
        particle = ParticleList_Next((ParticleList *)((int *)&emitter->particles)))
        particle->flags &= ~PARTICLE_NEW;
}

void Emitter_DrawKind4(Addr emitter, Addr pack)
{
    EffectScreen_UseDrawBuffer();
    Emitter_DrawScreenParticles(emitter, pack);
}

void Emitter_DrawKind6(Addr emitter, Addr pack)
{
    EffectScreen_UseDrawBuffer();
    Emitter_DrawScreenParticles(emitter, pack);
}

void Emitter_DrawFlares(Emitter *emitter, void *pack)
{
    UAddr edram = (UAddr)sceGeEdramGetAddr();
    Addr v = (edram + (int)g_EffectWorkBuffer.screenY + (int)g_EffectWorkBuffer.screenX + 0x883C0) & 0xFFFF;
    unsigned short *p = (unsigned short *)KeyAnim_GetKey((Addr)((void *)AS_POINTER(emitter->directionKeys)), 0x1C, 0);
    if (*p != 0 && v >= *p) {
        g_EffectWorkBuffer.flags &= ~EFFECT_WORK_FLARE_VISIBLE;
    }
    if (g_EffectWorkBuffer.flags & EFFECT_WORK_FLARE_VISIBLE) {
        Mat44A proj;
        Mat44A view;
        Vec3WA at;
        Vec3WA eye;
        Vec3WA up;
        Addr vtype = GU_VERTEX_UV | GU_VERTEX_POS;
        int i;
        at.x = 0.0f;
        at.y = 0.0f;
        at.z = 0.0f;
        at.w = 0;
        eye.x = 0.0f;
        eye.y = 0.0f;
        eye.z = 1.0f;
        eye.w = 0;
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        up.w = 0;
        Vfpu_Mat4Identity(&proj);
        sceVfpuOrthoMatrix(&proj, 0.0f, 480.0f, 272.0f, 0.0f, 0.01f, 3000.0f);
        sceGuSetMatrix(GU_MATRIX_PROJECTION, &proj);
        Vfpu_Mat4Identity(&view);
        Vfpu_Mat4LookAt(&view, &eye, &at, &up);
        sceGuSetMatrix(GU_MATRIX_VIEW, &view);
        sceGuEnable(GU_TEXTURE);
        sceGuDepthMask(1);
        sceGuDisable(GU_DEPTH_TEST);
        for (i = 0; i < g_EffectWorkBuffer.count; i++) {
            short *q = (short *)KeyAnim_GetKey((Addr)emitter->textureKeys, 0xC, i);
            EffectPack_BindTexture((EffectPack *)pack, q[4], 0, (Addr)((void *)AS_POINTER(emitter->textureWrap)));
            sceGuColor(g_EffectWorkBuffer.colors[i]);
            sceGuDrawArray(GU_TRIANGLE_STRIP, (void *)vtype, 4, 0, &g_EffectWorkBuffer.quads[i]);
        }
        sceGuDisable(GU_TEXTURE);
        sceGuDepthMask(0);
    }
}

void Emitter_DrawBlur(Addr emitter, Addr pack)
{
    EffectScreen_CopyToWork(0xFFFFFF);
    Emitter_DrawScreenParticles(emitter, pack);
}

void Emitter_DrawKind9(Addr emitter, Addr pack)
{
    Emitter_DrawScreenParticles(emitter, pack);
}

static __inline int IsTinted(Effect *effect)
{
    return ((unsigned int)effect->flags & EFFECT_TINTED) >> 4;
}

void Emitter_PrepareDraw(Emitter *emitter, void *pack)
{
    EffectRenderContext *effectRenderContext;
    Particle *particle;
    if (emitter->particles.count == 0) {
        return;
    }
    effectRenderContext = (EffectRenderContext *)EffectRender_GetContext();
    effectRenderContext->emitter = emitter;
    effectRenderContext->pack = (EffectPack *)pack;
    effectRenderContext->mode = emitter->kind;
    effectRenderContext->kind = PositionKeys_GetAttachKind((char *)AS_POINTER(emitter->positionKeys));
    if (emitter->kind == EMITTER_POINTS) {
        effectRenderContext->space = ROTATION_FREE;
    } else {
        effectRenderContext->space = RotationKeys_GetMode((char *)emitter->rotationKeys);
    }
    effectRenderContext->follow = ((unsigned int)emitter->flags2 & EMITTER_FOLLOW_MASK) >> 1;
    effectRenderContext->noScale =
        (PositionKeys_GetAttachKind((char *)AS_POINTER(emitter->positionKeys)) == ATTACH_CAMERA_XZ ||
            PositionKeys_GetAttachKind((char *)AS_POINTER(emitter->positionKeys)) == ATTACH_CAMERA)
            ? 1
            : 0;
    effectRenderContext->onScreen = ((unsigned int)emitter->flags & EMITTER_ON_SCREEN) >> 4;
    if (emitter->offsetKeys) {
        effectRenderContext->ofsScale = OffsetKeys_IsScaled((char *)emitter->offsetKeys);
    } else {
        effectRenderContext->ofsScale = 0;
    }
    effectRenderContext->needsMatrix = ((emitter->flags & EMITTER_FOLLOWED) || emitter->kind == EMITTER_TRAILS) ? 1 : 0;
    effectRenderContext->color =
        IsTinted((Effect *)EffectContext_GetEffect()) ? &((Effect *)EffectContext_GetEffect())->color : 0;
    emitter->quadCount = 0;
    particle = ParticleList_First(&emitter->particles);
    while (particle) {
        Particle_PrepareDraw(particle);
        Particle_CheckVisible(particle, emitter, 0);
        if (particle->flags & PARTICLE_VISIBLE) {
            emitter->quadCount++;
        }
        particle = ParticleList_Next(&emitter->particles);
    }
}
