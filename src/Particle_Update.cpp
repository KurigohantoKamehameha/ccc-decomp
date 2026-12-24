#include "game/emitter.h"
#include "game/particle.h"

extern "C" {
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

Particle *ParticlePool_Get(short);
float EffectTime_GetStep(void);
void EffectTime_SetParticleStep(float);
int EffectTime_GetTag(void);
int KeyAnim_IsConstant(void *);
int PositionKeys_GetAttachKind(char *);
void *EmitterPool_Get(short);
int Emitter_HasParticle(void *, short);
float EffectTime_GetParticleStep(void);
int Trail_IsDone(int);
void Trail_DropOldest(int, float);
int KeyAnim_IsActive(void *);
int KeyAnim_IsFlag4(void *);
void TextureAnim_Update(void *, char *);
void UvAnim_Update(void *, char *);
void ScaleAnim_Update(void *, char *);
void SpeedAnim_Update(void *, char *);
void RotAnim_Update(void *, char *);
void ColorAnim_Update(void *, char *);
void ForceAnim_Update(void *, char *);
void OffsetAnim_Update(void *, char *);
void Particle_UpdateMove(Q *, Emitter *);
void Particle_UpdateModelSpeed(Q *, Emitter *);
void Particle_AddLight(Q *, Emitter *);
void Particle_UpdateSpin(Q *, Emitter *);
void Particle_MarkTrailDirty(Q *, Emitter *);
void Particle_BuildFlare(Q *, Emitter *);
void Particle_UpdateBlur(Q *, Emitter *);
int RotationKeys_GetMode(char *);
int func_08956138(char *);
void Particle_UpdateRotation(Q *, int, int);

static __inline void Disp(Q *q, Emitter *o, int kind)
{
    switch (kind) {
    case 2:
        Particle_UpdateModelSpeed(q, o);
        break;
    case 3:
        Particle_AddLight(q, o);
        break;
    case 4:
        Particle_UpdateSpin(q, o);
        break;
    case 5:
        Particle_MarkTrailDirty(q, o);
        break;
    case 7:
        Particle_BuildFlare(q, o);
        break;
    case 8:
        Particle_UpdateBlur(q, o);
        break;
    }
}

static __inline void Disp2(Q *q, Emitter *o, int *kind)
{
    switch (*kind) {
    case 2:
        Particle_UpdateModelSpeed(q, o);
        break;
    case 3:
        Particle_AddLight(q, o);
        break;
    case 4:
        Particle_UpdateSpin(q, o);
        break;
    case 5:
        Particle_MarkTrailDirty(q, o);
        break;
    case 7:
        Particle_BuildFlare(q, o);
        break;
    case 8:
        Particle_UpdateBlur(q, o);
        break;
    }
}

static __inline void Disp3(Q *q, Emitter *o, short kind)
{
    switch (kind) {
    case 2:
        Particle_UpdateModelSpeed(q, o);
        break;
    case 3:
        Particle_AddLight(q, o);
        break;
    case 4:
        Particle_UpdateSpin(q, o);
        break;
    case 5:
        Particle_MarkTrailDirty(q, o);
        break;
    case 7:
        Particle_BuildFlare(q, o);
        break;
    case 8:
        Particle_UpdateBlur(q, o);
        break;
    }
}

static __inline void Disp4(Q *q, Emitter *o, int kind)
{
    switch (kind - 2) {
    case 0:
        Particle_UpdateModelSpeed(q, o);
        break;
    case 1:
        Particle_AddLight(q, o);
        break;
    case 2:
        Particle_UpdateSpin(q, o);
        break;
    case 3:
        Particle_MarkTrailDirty(q, o);
        break;
    case 5:
        Particle_BuildFlare(q, o);
        break;
    case 6:
        Particle_UpdateBlur(q, o);
        break;
    }
}

void Particle_Update(Q *q, Emitter *o)
{
    int kind;
    if (!(q->state & 2)) {
        Particle *t = ParticlePool_Get(q->parent);
        if (t && t->node < 0)
            q->parent = -1;
        kind = o->kind;
        EffectTime_SetParticleStep(EffectTime_GetStep() * q->timeScale);
        if (EffectTime_GetTag() && KeyAnim_IsConstant(q->colorAnim) && !q->alpha)
            q->state &= ~1;
        if (o->flags2 & 6 && PositionKeys_GetAttachKind((char *)o->positionKeys) == 6) {
            void *p = EmitterPool_Get(o->parentEmitter);
            if (!p || !Emitter_HasParticle(p, q->parent)) {
                q->state &= ~1;
                q->life = 0.0f;
            }
        }
        if (!(q->state & 1)) {
            q->life -= EffectTime_GetParticleStep();
            if (q->life < 0.0f && q->time != 0.0f) {
                if (kind == 5 && q->alpha && !Trail_IsDone(q->model)) {
                    Trail_DropOldest(q->model, 1.0f);
                    goto end;
                }
                q->state |= 2;
                goto end;
            }
        }
        if (KeyAnim_IsActive(q->textureAnim))
            TextureAnim_Update(q->textureAnim, (char *)o->textureKeys);
        if (KeyAnim_IsActive(q->sCC))
            UvAnim_Update(q->sCC, (char *)o->uvKeys);
        if (KeyAnim_IsActive(q->sDC))
            UvAnim_Update(q->sDC, (char *)o->uvKeys2);
        if (KeyAnim_IsActive(q->scaleAnim))
            ScaleAnim_Update(q->scaleAnim, (char *)o->scaleKeys);
        if (KeyAnim_IsActive(q->speedAnim))
            SpeedAnim_Update(q->speedAnim, (char *)o->speedKeys);
        if (KeyAnim_IsActive(q->rotationAnim))
            RotAnim_Update(q->rotationAnim, (char *)o->rotationKeys);
        if (KeyAnim_IsActive(q->colorAnim))
            ColorAnim_Update(q->colorAnim, (char *)o->colorKeys);
        if (KeyAnim_IsActive(q->forceAnim) || KeyAnim_IsFlag4(q->forceAnim))
            ForceAnim_Update(q->forceAnim, (char *)o->forceKeys);
        if (KeyAnim_IsActive(q->offsetAnim))
            OffsetAnim_Update(q->offsetAnim, (char *)o->offsetKeys);
        Particle_UpdateMove(q, o);
        {
            int k = kind;
            Disp(q, o, k);
        }
        int n = 4;
        int k, m;
        if (o->kind != 1)
            n = RotationKeys_GetMode((char *)o->rotationKeys);
        k = n;
        m = func_08956138((char *)o->rotationKeys);
        if (q->time == 0.0f) {
            Particle_UpdateRotation(q, k, m);
        } else if (n == 7) {
            if (q->x != q->ox || q->y != q->oy || q->z != q->oz)
                Particle_UpdateRotation(q, k, m);
        } else if (KeyAnim_IsActive(q->rotationAnim)) {
            Particle_UpdateRotation(q, k, m);
        }
        q->time += EffectTime_GetParticleStep();
    }
end:;
}
}
