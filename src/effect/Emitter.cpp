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
#include "game/effect_render_funcs.h"
#include "game/effect_render_globals.h"
#include "game/effect_screen_funcs.h"
#include "game/effect_time_funcs.h"
#include "game/emitter_dir_anim_funcs.h"
#include "game/emitter_funcs.h"
#include "game/emitter_pool_funcs.h"
#include "game/emitter_pos_anim_funcs.h"
#include "game/emitter_rate_anim_funcs.h"
#include "game/emitter_shape_anim_funcs.h"
#include "game/force_anim_globals.h"
#include "game/key_anim_funcs.h"
#include "game/mat4_funcs.h"
#include "game/math_funcs.h"
#include "game/model_funcs.h"
#include "game/particle.h"
#include "game/particle_funcs.h"
#include "game/particle_list_funcs.h"
#include "game/particle_spawn.h"
#include "game/position_keys_funcs.h"
#include "game/psp_funcs.h"
#include "game/random_funcs.h"
#include "game/shape_keys_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern const Vec3 D_08A1F678;
extern const Vec3 D_08A1F684;
extern void *sceGeEdramGetAddr(void);
}

void Emitter_UpdateSpawn(Emitter *emitter)
{
    if (KeyAnim_IsConstant((KeyAnim *)&emitter->rate) && emitter->rate.count == 0) {
        emitter->flags &= ~2;
    } else if (emitter->parentEmitter >= 0) {
        Emitter_SpawnFromParent(emitter);
    } else {
        Emitter_SpawnParticles(emitter);
    }
}

void Emitter_UpdateParticles(Emitter *emitter)
{
    int iVar1;
    int iVar2;

    iVar2 = ((int)emitter) + 0xe0;
    iVar1 = (int)ParticleList_First((ParticleList *)((unsigned short *)iVar2));
    if (iVar1 != 0) {
        do {
            Particle_Update((void *)iVar1, emitter);
            if ((*(char *)(iVar1 + 0x23c) & 2) != 0) {
                ParticleList_RemoveCurrent((ParticleListView *)((short *)iVar2));
            }
            iVar1 = (int)ParticleList_Next((ParticleList *)((unsigned short *)iVar2));
        } while (iVar1 != 0);
    }
}

void Emitter_DrawByKind(Emitter *emitter, int a)
{
    switch (*(int *)(((int)emitter) + 0xA8)) {
    case 4:
        Emitter_DrawKind4((int)emitter, a);
        break;
    case 6:
        Emitter_DrawKind6((int)emitter, a);
        break;
    case 7:
        Emitter_DrawFlares(emitter, (void *)a);
        break;
    case 8:
        Emitter_DrawBlur((int)emitter, a);
        break;
    case 9:
        Emitter_DrawKind9((int)emitter, a);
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
        if (particle->flags & 8) {
            Particle_BuildQuad(particle, emitter, i * 4);
            i++;
        }
    }
}

void Emitter_Clear(Emitter *emitter)
{
    sceVfpuMemset((unsigned char *)emitter, 0, 0xFC);
    (*(short *)((char *)emitter + 0xD8)) = -1;
    (*(short *)((char *)emitter + 0xDA)) = -1;
    (*(int *)((char *)emitter + 0xAC)) = 2;
    (*(int *)((char *)emitter + 0xF4)) = 1;
    (*(int *)((char *)emitter + 0xF8)) = 1;
    ParticleList_Init((ParticleList *)(void *)((signed char *)emitter + 0xE0));
}

#define NULL 0

int Emitter_HasParticle(int arg0, short arg1)
{
    int temp_s0;
    void *var_a0;

    if (arg1 >= 0) {
        temp_s0 = arg0 + 0xE0;
        var_a0 = ParticleList_First((ParticleList *)temp_s0);
        if (var_a0 != NULL) {
        loop_2:
            if (arg1 != (*(short *)((char *)var_a0 + 0x23E))) {
                var_a0 = ParticleList_Next((ParticleList *)temp_s0);
                if (var_a0 == NULL) {
                    return 0;
                }
                goto loop_2;
            }
            return 1;
        }
    }
    return 0;
}

void Emitter_ApplyDepthFade(Emitter *emitter, float t, unsigned char *a)
{
    signed char f = emitter->flags;
    if ((f & 0x40) && t <= 0.0f && t > emitter->fadeInStart) {
        float k = 1.0f - (t - emitter->fadeInStart) * emitter->fadeInRate;
        if (k <= 0.0f)
            k = 0.0f;
        *a = *a * k;
    } else if ((f & 0x80) && t < emitter->fadeOutEnd) {
        float k = 1.0f - (emitter->fadeOutEnd - t) * emitter->fadeOutRate;
        if (k <= 0.0f)
            k = 0.0f;
        *a = *a * k;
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
            if (emitter->parentEmitter >= 0 || (emitter->flags & 2) || (emitter->flags & 1) ||
                emitter->time < emitter->endTime || !(emitter->flags2 & 0x20)) {
                Emitter_UpdateSpawn(emitter);
                Emitter_UpdateParticles(emitter);
                Emitter_PrepareDraw(emitter, effect->tracks);
                Emitter_BuildQuads(emitter);
            } else if (emitter->particles.count == 0) {
                emitter->flags |= 4;
            } else {
                Emitter_UpdateParticles(emitter);
                Emitter_PrepareDraw(emitter, effect->tracks);
                Emitter_BuildQuads(emitter);
            }
        }
        emitter->time += dt;
    }
}

void Emitter_SetBlend(Emitter *emitter)
{
    int one = 1;
    int c;
    if (D_08AEFE70 != emitter->kind) {
        if (!emitter->kind) {
            EffectRender_ResetColor();
        }
        D_08AEFE70 = emitter->kind;
    }
    c = ColorKeys_GetBlend(emitter->colorKeys);
    if (c != D_08AEFE74) {
        if (c == 0) {
            sceGuBlendFunc(0, 2, 3, 0, 0);
        } else if (c == one) {
            sceGuBlendFunc(0, 2, 10, 0, -1);
        } else if (c == 2) {
            sceGuBlendFunc(2, 2, 10, 0, -1);
        } else if (c == 3) {
            sceGuBlendFunc(1, 2, 0, 0, 0);
        }
        D_08AEFE74 = c;
    }
    EffectRender_ResetDepth();
    EffectRender_ResetTexCount();
    sceGuDepthMask(1);
}

void Emitter_Draw(Emitter *emitter, int x)
{
    Emitter_SetBlend(emitter);
    if (emitter->flags & 0x10)
        EffectRender_Begin2D();
    else
        EffectRender_Begin3D();
    if (PositionKeys_GetAttachKind((char *)emitter->positionKeys) == 0x12)
        sceGuSetStatus(1, 0);
    if (emitter->kind) {
        void *e;
        for (e = ParticleList_First(&emitter->particles); e; e = ParticleList_Next(&emitter->particles))
            Particle_Draw((Particle *)e, emitter, x);
    } else
        Emitter_DrawBatch(emitter, (void *)x);
    Emitter_DrawByKind(emitter, x);
}

void Emitter_DrawScreenParticles(int arg0, int arg1)
{
    int temp_s2;
    int var_a0;

    temp_s2 = arg0 + 0xE0;
    var_a0 = (int)ParticleList_First((ParticleList *)temp_s2);
    if (var_a0 != 0) {
        do {
            Particle_DrawScreen((void *)var_a0, (Emitter *)arg0, arg1);
            var_a0 = (int)ParticleList_Next((ParticleList *)temp_s2);
        } while (var_a0 != 0);
    }
}

float Emitter_GetMaxLife(Emitter *emitter)
{
    float m = 0.0f;
    if (emitter) {
        void *l = ((char *)&emitter->particles);
        Particle *particle;
        for (particle = ParticleList_First((ParticleList *)l); particle;
            particle = ParticleList_Next((ParticleList *)l)) {
            if (!(particle->life <= m))
                m = particle->life;
        }
    }
    return m;
}

static __inline unsigned char Mode(Emitter *emitter)
{
    return ((unsigned)(emitter->flags2 & 6)) >> 1;
}

void Emitter_GetSpawnBase(Emitter *emitter, Vec3 *out, Vec3 *d, Particle *particle, Vec3 *src)
{
    Effect *effect = (Effect *)EffectContext_GetEffect();
    unsigned m = PositionKeys_GetAttachKind((char *)emitter->positionKeys);
    switch (m) {
    case 0:
    case 12:
        *out = *src;
        break;
    case 6:
        if (particle && !(emitter->flags2 & 6)) {
            Vec3 t;
            if (Mode((Emitter *)EmitterPool_GetParent(emitter->id))) {
                Particle_GetAttachPos(
                    particle, &t, emitter, (int)effect->tracks, (Model *)(emitter->rate.interval <= 0.0f));
            } else {
                Vec3 *w = !(emitter->rate.interval <= 0.0f) ? &particle->position : &particle->previousPosition;
                t = *w;
            }
            Vfpu_Vec3Add(out, &t, src);
        } else {
            *out = *src;
        }
        break;
    case 11:
        out->x = src->x + 240.0f;
        out->y = src->y + 136.0f;
        out->z = src->z;
        break;
    case 16: {
        Mat4A a;
        Vec3 v;
        EffectCamera_GetBasis((Mat44 *)&a);
        EffectCamera_GetEye(&v);
        out->x = src->x;
        out->y = 0.0f;
        out->z = src->z;
        Mat4_TransformDir((float *)out, (const float *)out, (const float *)&a);
        out->x += v.x;
        out->y = src->y;
        out->z += v.z;
        break;
    }
    case 17:
    case 18: {
        int k = emitter->flags2 & 6;
        if (k == 0) {
            Mat4A a, b, c;
            Vec3 v;
            Vfpu_Mat4Identity(&b);
            Vfpu_Mat4Identity(&a);
            EffectCamera_GetBasis((Mat44 *)&a);
            EffectCamera_GetEye(&v);
            sceVfpuMatrix4RotY(&b, &b, Math_DegToRad(180.0f));
            Vfpu_Mat4Mul(&c, &a, &b);
            Mat4_TransformDir((float *)out, (const float *)src, (const float *)&c);
            Vfpu_Vec3Add(out, &v, out);
        } else if (k == 2) {
            Mat4A a, b, c;
            Vfpu_Mat4Identity(&b);
            Vfpu_Mat4Identity(&a);
            EffectCamera_GetBasis((Mat44 *)&a);
            sceVfpuMatrix4RotY(&b, &b, Math_DegToRad(180.0f));
            Vfpu_Mat4Mul(&c, &a, &b);
            Mat4_TransformDir((float *)out, (const float *)src, (const float *)&c);
        } else {
            *out = *src;
        }
    } break;
    case 21:
        if (effect->skeleton && !(emitter->flags2 & 6)) {
            Vec3 t;
            Model_GetPosition((Model *)effect->skeleton, &t);
            Vfpu_Vec3Add(out, &t, src);
        } else {
            *out = *src;
        }
        break;
    case 22:
        if (effect->skeleton && !(emitter->flags2 & 6)) {
            Vec3 t;
            Model_GetPosition((Model *)effect->skeleton, &t);
            out->x = src->x + t.x;
            out->y = src->y;
            out->z = src->z + t.z;
        } else {
            *out = *src;
        }
        break;
    default:
        if (m >= 0x1A && m < 0x402) {
            if (BoneRef_IsValid((void *)effect->skeleton) && !(emitter->flags2 & 6)) {
                Vec3 t;
                Bone_LoadPositionOrZero(&t, (int)((void *)effect->skeleton), m - 0x1A);
                Vfpu_Vec3Add(out, &t, src);
            } else {
                *out = *src;
            }
        } else {
            out->x = 0.0f;
            out->y = 0.0f;
            out->z = 0.0f;
        }
        break;
    }
    if (d) {
        if (src->x != out->x || src->y != out->y || src->z != out->z)
            Vfpu_Vec3Sub(d, out, src);
        else
            *d = *out;
    }
}

typedef struct Joint {
    char pad[0x134];
    Vec3 rot;
} Joint;

void Emitter_GetSpawnOffset(Emitter *emitter, Mat4A *out, Particle *particle, Vec3 *val, Mat4A *m)
{
    Effect *effect = (Effect *)EffectContext_GetEffect();
    int id;
    switch (ShapeKeys_GetShape((char *)emitter->shapeKeys)) {
    case 0:
        Random_VecOnSphere(out, Random_Float01() * *((float *)val));
        break;
    case 1:
        Random_VecOnSphere(out, *((float *)val));
        break;
    case 2:
        Random_VecInBox(out, (Vec3 *)((float *)val));
        break;
    case 3:
        Random_VecOnCircle((Vec3 *)out, (float *)val);
        break;
    case 4:
        Random_VecInSphere((Vec3 *)out, (float *)val);
        break;
    }
    if (ShapeKeys_IsAttachRotated((char *)emitter->shapeKeys)) {
        id = PositionKeys_GetAttachKind((char *)emitter->positionKeys);
        switch (id) {
        case 6:
            if ((Joint *)particle) {
                sceVfpuMatrix4Rot(m, m, &((Joint *)particle)->rot);
                Mat4_TransformDir((float *)out, (const float *)out, (const float *)m);
            }
            break;
        case 0x15:
        case 0x16:
            if (effect->skeleton)
                Mat4_TransformDir((float *)out, (const float *)out, (const float *)m);
            break;
        default:
            if ((unsigned int)id >= 0x1A && (unsigned int)id < 0x402 && effect->skeleton) {
                Mat4A t;
                Bone_LoadRotation(&t, (int)((void *)effect->skeleton), id - 0x1A);
                Mat4_TransformDir((float *)out, (const float *)out, (const float *)&t);
            }
            break;
        }
    }
    if (m)
        Mat4_TransformDir((float *)out, (const float *)out, (const float *)m);
}

void Emitter_GetSpawnDirection(Emitter *emitter, Vec3 *out, Mat4A *m, Vec3 *v, Vec3 *a, Vec3 *b, float ang, float rnd)
{
    Mat4A t;
    Effect *effect = (Effect *)EffectContext_GetEffect();
    int kind = DirectionKeys_GetAttachKind((char *)emitter->directionKeys);
    int mode = DirectionKeys_GetMode((char *)emitter->directionKeys);
    Vfpu_Mat4Identity(&t);
    switch (kind) {
    case 0:
    case 11:
    case 12:
        *out = *v;
        break;
    case 6:
        if (m && (emitter->flags2 & 6) == 4) {
            Mat4_TransformDir((float *)out, (const float *)v, (const float *)m);
        } else {
            *out = *v;
        }
        break;
    case 21:
    case 22: {
        void *sk = (void *)effect->skeleton;
        if (sk && (emitter->flags2 & 6) != 4) {
            Mat4A u;
            Model_GetRotation((char **)sk, &u);
            Mat4_TransformDir((float *)out, (const float *)v, (const float *)&u);
        } else {
            *out = *v;
        }
        break;
    }
    case 17:
    case 18: {
        Mat4A u;
        EffectCamera_GetView(&u);
        Vfpu_Mat4InverseRigid(&u, &u);
        Mat4_TransformDir((float *)out, (const float *)v, (const float *)&u);
        break;
    }
    default:
        if ((unsigned int)kind >= 0x1A && (unsigned int)kind < 0x402) {
            void *sk = (void *)effect->skeleton;
            if (sk && (emitter->flags2 & 6) != 4) {
                Mat4A u;
                Bone_LoadRotation(&u, (int)sk, kind - 0x1A);
                Mat4_TransformDir((float *)out, (const float *)v, (const float *)&u);
            } else {
                *out = *v;
            }
        } else {
            out->x = 0.0f;
            out->y = 0.0f;
            out->z = 0.0f;
        }
        break;
    }
    if (mode == 0) {
    } else if (mode == 1) {
        out->x = b->x - a->x;
        out->y = b->y - a->y;
        out->z = b->z - a->z;
        Vfpu_Vec3Normalize(out, out);
    } else if (mode == 2) {
        out->x = a->x - b->x;
        out->y = a->y - b->y;
        out->z = a->z - b->z;
        Vfpu_Vec3Normalize(out, out);
        ;
    }
    if (ang != 0.0f || rnd != 0.0f) {
        Vec3 ax;
        float s = Random_Sign();
        ang = s * (ang + Random_Float01() * rnd);
        if (ang != 0.0f) {
            if (Vfpu_Fabsf(Vfpu_Vec3Dot(&D_08A1F678, out)) < 0.9999f)
                Vfpu_Vec3Cross(&ax, &D_08A1F678, out);
            else
                Vfpu_Vec3Cross(&ax, &D_08A1F684, out);
            if (out->x != 0.0f || out->y != 0.0f || out->z != 0.0f) {
                Mat4_FromAxisAngle((Mat4 *)&t, &t, (Vec4 *)out, Random_FloatSigned() * D_08A1F750);
                Mat4_TransformDir((float *)&ax, (const float *)&ax, (const float *)&t);
                Mat4_FromAxisAngle((Mat4 *)&t, &t, (Vec4 *)&ax, Math_DegToRad(ang));
                Mat4_TransformDir((float *)out, (const float *)out, (const float *)&t);
            }
        }
    }
}

typedef struct M4 M4;

void Emitter_SpawnParticles(Emitter *emitter)
{
    ParticleSpawn p;
    Vec3 pos;
    Vec3 a;
    Vec3 b;
    Vec3 q;
    Vec3 c;
    float dt;
    int first;
    int i;
    float cur;
    if (!emitter)
        return;
    dt = emitter->time - emitter->lastSpawnTime;
    first = emitter->flags & 1;
    if (first) {
        emitter->flags &= ~1;
    } else {
        EmitterPosAnim_Update(&emitter->position, emitter->positionKeys);
        EmitterShapeAnim_Update(&emitter->shape, emitter->shapeKeys);
        EmitterDirAnim_Update(&emitter->direction, emitter->directionKeys);
        EmitterRateAnim_Update(&emitter->rate, emitter->rateKeys);
    }
    if (emitter->rate.count == 0)
        return;
    if (!first && dt < emitter->rate.interval)
        return;
    {
        float step, gap, f0, f1;
        M4 *m;
        sceVfpuMemset((unsigned char *)&p, 0, sizeof(ParticleSpawn));
        step = EffectTime_GetStep();
        m = (M4 *)Emitter_BuildRotation(emitter, &emitter->shape.rotation);
        p.emitter = emitter;
        p.time = emitter->time;
        p.parent = -1;
        p.index = emitter->index;
        gap = emitter->rate.interval * step;
        Emitter_GetSpawnBase(emitter, &pos, &p.origin, 0, &emitter->position.position);
        a = emitter->shape.size;
        b = emitter->direction.direction;
        f0 = emitter->direction.spreadAngle;
        f1 = emitter->direction.spreadRandom;
        for (cur = 0.0f; cur < step; cur += gap) {
            if (!first) {
                if (!(emitter->flags & 2) && !(emitter->time + cur < emitter->endTime))
                    break;
            } else {
                if (!(emitter->flags & 2) && !(emitter->time + cur < emitter->endTime) && cur != 0.0f)
                    break;
            }
            if (first)
                q = pos;
            else
                Vfpu_Vec3Lerp(&q, &emitter->lastPosition, &pos, 1.0f - cur / step);
            for (i = 0; i < emitter->rate.count; i++) {
                Emitter_GetSpawnOffset(emitter, (Mat4A *)&c, 0, &a, (Mat4A *)m);
                Vfpu_Vec3Add(&p.position, &q, &c);
                Emitter_GetSpawnDirection(emitter, &p.velocity, 0, &b, &p.position, &pos, f0, f1);
                if (emitter->flags & 0x10) {
                    p.origin.z = 0.0f;
                    p.position.z = 0.0f;
                    p.velocity.z = 0.0f;
                }
                ParticleList_Spawn(&emitter->particles, &p);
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
    Emitter *sa;
    M4 *en;
    ParticleSpawn arg;
    void *r2;
    float s;
    int zn;
    unsigned ta;
    float d2;
    float step, gap;
    sceVfpuMemset((unsigned char *)&arg, 0, sizeof(ParticleSpawn));
    float ja;
    Particle *particle;
    zn = 0;
    sa = (Emitter *)EmitterPool_GetParent(emitter->id);
    r2 = &sa->particles;
    arg.emitter = emitter;
    arg.time = emitter->time;
    arg.index = emitter->index;
    step = EffectTime_GetStep();
    gap = emitter->rate.interval;
    en = (M4 *)Emitter_BuildRotation(emitter, &emitter->shape.rotation);
    for (particle = ParticleList_First((ParticleList *)r2); particle;
        particle = ParticleList_Next((ParticleList *)r2)) {
        float va;
        float c2;
        float last = Get(particle, sa->index);
        va = sa->time - step;
        c2 = va - last;
        if (c2 < emitter->startTime || (!(c2 < emitter->endTime) && !((unsigned)emitter->flags & 2))) {
            if (c2 < emitter->startTime || (emitter->flags2 & 0x20))
                continue;
        }
        if (emitter->rate.interval > 0.0f) {
            Vec3 pos;
            float ax;
            Vec3 rel;
            ta = 0;
            float prev = Get(particle, emitter->index);
            s = c2 - emitter->startTime;
            d2 = prev;
            if (s < step)
                ta = 1;
            ja = va - d2;
            if (!ta && ja < emitter->rate.interval)
                continue;
            arg.parent = particle->node;
            Emitter_GetSpawnBase(emitter, &pos, &arg.origin, particle, &emitter->position.position);
            for (ax = 0.0f; ax < step; ax += gap) {
                if (!(emitter->flags & 2) && !(emitter->time + ax < emitter->endTime) && ax != 0.0f) {
                    if (emitter->flags2 & 0x20)
                        break;
                }
                for (zn = 0; zn < emitter->rate.count; zn = zn + 1) {
                    Emitter_GetSpawnOffset(emitter, (Mat4A *)&rel, particle, &emitter->shape.size, (Mat4A *)en);
                    Vfpu_Vec3Add(&arg.position, &pos, &rel);
                    Emitter_GetSpawnDirection(emitter, &arg.velocity, (Mat4A *)particle, &emitter->direction.direction,
                        &arg.position, &arg.position, emitter->direction.spreadAngle, emitter->direction.spreadRandom);
                    if (emitter->flags & 0x10) {
                        arg.origin.z = 0.0f;
                        arg.position.z = 0.0f;
                        arg.velocity.z = 0.0f;
                    }
                    ParticleList_Spawn(&emitter->particles, &arg);
                }
            }
            Set(particle, emitter->index, va);
        } else if (0x40 & particle->state) {
            arg.parent = particle->node;
            Vec3 pos;
            Emitter_GetSpawnBase(emitter, &pos, &arg.origin, particle, &emitter->position.position);
            Vec3 rel;
            for (zn = 0; emitter->rate.count > zn; ++zn) {
                Emitter_GetSpawnOffset(emitter, (Mat4A *)&rel, particle, &emitter->shape.size, (Mat4A *)en);
                Vfpu_Vec3Add(&arg.position, &pos, &rel);
                Emitter_GetSpawnDirection(emitter, &arg.velocity, (Mat4A *)particle, &emitter->direction.direction,
                    &arg.position, &arg.position, emitter->direction.spreadAngle, emitter->direction.spreadRandom);
                if (emitter->flags & 0x10) {
                    arg.origin.z = 0.0f;
                    arg.position.z = 0.0f;
                    arg.velocity.z = 0.0f;
                }
                ParticleList_Spawn(&emitter->particles, &arg);
            }
        }
    }
}

void Emitter_DrawBatch(Emitter *emitter, void *dst)
{
    Mat4 m;
    int n;
    int size;
    void *v;
    Particle *particle = ParticleList_First((ParticleList *)((int *)&emitter->particles));
    n = emitter->quadCount;
    sceGuTexOffset(0.0f, 0.0f);
    Vfpu_Mat4Identity(&m);
    sceGuSetMatrix(2, &m);
    size = n * 0x60;
    if (particle->texture >= 0)
        EffectPack_BindTexture((EffectPack *)dst, particle->texture, 0, emitter->textureWrap);
    EffectRender_SetDepthTest(particle, KeyAnim_IsFlag4((KeyAnim *)&particle->textureAnim));
    if (particle->texture >= 0) {
        v = sceGuGetMemory(size);
        sceVfpuMemcpy((unsigned int *)v, (const unsigned int *)emitter->quads, size);
        sceGuEnable(9);
        sceGuDrawArrayN(4, 0x19F, 4, n, 0, v);
        sceGuDisable(9);
    } else {
        v = sceGuGetMemory(size);
        sceVfpuMemcpy((unsigned int *)v, (const unsigned int *)emitter->quads, size);
        sceGuDrawArrayN(4, 0x19F, 4, n, 0, v);
    }
    for (particle = ParticleList_First((ParticleList *)((int *)&emitter->particles)); particle;
        particle = ParticleList_Next((ParticleList *)((int *)&emitter->particles)))
        particle->flags &= ~0x10;
}

void Emitter_DrawKind4(int p0, int p1)
{
    EffectScreen_UseDrawBuffer();
    Emitter_DrawScreenParticles(p0, p1);
}

void Emitter_DrawKind6(int p0, int p1)
{
    EffectScreen_UseDrawBuffer();
    Emitter_DrawScreenParticles(p0, p1);
}

typedef struct Strip {
    char pad00[0x50];
} Strip;

typedef struct Global {
    char pad00[0x40];
    unsigned char count;
    unsigned char pad41[3];
    Strip strips[10];
    int colors[11];
    float screenX;
    float screenY;
    int f398;
    signed char flags;
} Global;

extern "C" {
extern Global g_EffectWorkBuffer;
}

void Emitter_DrawFlares(Emitter *s0, void *s1)
{
    unsigned int edram = (unsigned int)sceGeEdramGetAddr();
    int v = (edram + (int)g_EffectWorkBuffer.screenY + (int)g_EffectWorkBuffer.screenX + 0x883C0) & 0xFFFF;
    unsigned short *p = (unsigned short *)KeyAnim_GetKey((int)((void *)s0->directionKeys), 0x1C, 0);
    if (*p != 0 && v >= *p) {
        g_EffectWorkBuffer.flags &= ~1;
    }
    if (g_EffectWorkBuffer.flags & 1) {
        Mat44A proj;
        Mat44A view;
        Vec3WA at;
        Vec3WA eye;
        Vec3WA up;
        int vtype = 0x183;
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
        sceGuSetMatrix(0, &proj);
        Vfpu_Mat4Identity(&view);
        Vfpu_Mat4LookAt(&view, &eye, &at, &up);
        sceGuSetMatrix(1, &view);
        sceGuEnable(9);
        sceGuDepthMask(1);
        sceGuDisable(1);
        for (i = 0; i < g_EffectWorkBuffer.count; i++) {
            short *q = (short *)KeyAnim_GetKey((int)s0->textureKeys, 0xC, i);
            EffectPack_BindTexture((EffectPack *)s1, q[4], 0, (int)((void *)s0->textureWrap));
            sceGuColor(g_EffectWorkBuffer.colors[i]);
            sceGuDrawArray(4, (void *)vtype, 4, 0, &g_EffectWorkBuffer.strips[i]);
        }
        sceGuDisable(9);
        sceGuDepthMask(0);
    }
}

void Emitter_DrawBlur(int p0, int p1)
{
    EffectScreen_CopyToWork(0xFFFFFF);
    Emitter_DrawScreenParticles(p0, p1);
}

void Emitter_DrawKind9(int a, int b)
{
    Emitter_DrawScreenParticles(a, b);
}
