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

void Particle_Update(void *q, Emitter *o)
{
    int kind;
    if (!(((Q *)q)->state & 2)) {
        Particle *t = ParticlePool_Get(((Q *)q)->parent);
        if (t && t->node < 0)
            ((Q *)q)->parent = -1;
        kind = o->kind;
        EffectTime_SetParticleStep(EffectTime_GetStep() * ((Q *)q)->timeScale);
        if (EffectTime_GetTag() && KeyAnim_IsConstant(((Q *)q)->colorAnim) && !((Q *)q)->alpha)
            ((Q *)q)->state &= ~1;
        if (o->flags2 & 6 && PositionKeys_GetAttachKind((char *)o->positionKeys) == 6) {
            void *p = EmitterPool_Get(o->parentEmitter);
            if (!p || !Emitter_HasParticle(p, ((Q *)q)->parent)) {
                ((Q *)q)->state &= ~1;
                ((Q *)q)->life = 0.0f;
            }
        }
        if (!(((Q *)q)->state & 1)) {
            ((Q *)q)->life -= EffectTime_GetParticleStep();
            if (((Q *)q)->life < 0.0f && ((Q *)q)->time != 0.0f) {
                if (kind == 5 && ((Q *)q)->alpha && !Trail_IsDone(((Q *)q)->model)) {
                    Trail_DropOldest(((Q *)q)->model, 1.0f);
                    goto end;
                }
                ((Q *)q)->state |= 2;
                goto end;
            }
        }
        if (KeyAnim_IsActive(((Q *)q)->textureAnim))
            TextureAnim_Update(((Q *)q)->textureAnim, (char *)o->textureKeys);
        if (KeyAnim_IsActive(((Q *)q)->sCC))
            UvAnim_Update(((Q *)q)->sCC, (char *)o->uvKeys);
        if (KeyAnim_IsActive(((Q *)q)->sDC))
            UvAnim_Update(((Q *)q)->sDC, (char *)o->uvKeys2);
        if (KeyAnim_IsActive(((Q *)q)->scaleAnim))
            ScaleAnim_Update(((Q *)q)->scaleAnim, (char *)o->scaleKeys);
        if (KeyAnim_IsActive(((Q *)q)->speedAnim))
            SpeedAnim_Update(((Q *)q)->speedAnim, (char *)o->speedKeys);
        if (KeyAnim_IsActive(((Q *)q)->rotationAnim))
            RotAnim_Update(((Q *)q)->rotationAnim, (char *)o->rotationKeys);
        if (KeyAnim_IsActive(((Q *)q)->colorAnim))
            ColorAnim_Update(((Q *)q)->colorAnim, (char *)o->colorKeys);
        if (KeyAnim_IsActive(((Q *)q)->forceAnim) || KeyAnim_IsFlag4(((Q *)q)->forceAnim))
            ForceAnim_Update(((Q *)q)->forceAnim, (char *)o->forceKeys);
        if (KeyAnim_IsActive(((Q *)q)->offsetAnim))
            OffsetAnim_Update(((Q *)q)->offsetAnim, (char *)o->offsetKeys);
        Particle_UpdateMove((Q *)q, o);
        {
            int k = kind;
            Disp((Q *)q, o, k);
        }
        int n = 4;
        int k, m;
        if (o->kind != 1)
            n = RotationKeys_GetMode((char *)o->rotationKeys);
        k = n;
        m = func_08956138((char *)o->rotationKeys);
        if (((Q *)q)->time == 0.0f) {
            Particle_UpdateRotation((Q *)q, k, m);
        } else if (n == 7) {
            if (((Q *)q)->x != ((Q *)q)->ox || ((Q *)q)->y != ((Q *)q)->oy || ((Q *)q)->z != ((Q *)q)->oz)
                Particle_UpdateRotation((Q *)q, k, m);
        } else if (KeyAnim_IsActive(((Q *)q)->rotationAnim)) {
            Particle_UpdateRotation((Q *)q, k, m);
        }
        ((Q *)q)->time += EffectTime_GetParticleStep();
    }
end:;
}
}
