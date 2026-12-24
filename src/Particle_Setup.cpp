#include "game/vec.h"
#include "game/particle_spawn.h"

struct E {
    char p[20];
    int textureKeys;
    char q[8];
    int scaleKeys, speedKeys, colorKeys;
    char *rotationKeys;
    int forceKeys, offsetKeys;
    char r[168 - 56];
    int kind;
    char s[192 - 172];
    float fC0;
    char t[213 - 196];
    signed char flags2;
    unsigned short particleLife;
    char u[222 - 216];
    unsigned char timeScaleRandom;
};

struct A {
    char p[128];
    float quaternion[4];
    Vec3 origin, position;
    char r[12];
    Vec3 velocity;
    int textureAnim[11], scaleAnim[8], speedAnim[4], rotationAnim[9], colorAnim[12], forceAnim[8], offsetAnim[7];
    float time, timeScale, life, fallSpeed;
    float spawnTimes[32];

    union {
        struct {
            signed char state, flags;
        };

        short both;
    };

    char s[4];
    short parent;
    int f244;
};

extern "C" {
float Random_FloatSigned(void);
void sceVfpuMemset(void *, int, int);
void TextureAnim_Init(void *, int);
void ScaleAnim_Init(void *, int, int);
void SpeedAnim_Init(void *, int);
void ColorAnim_Init(void *, int);
void ForceAnim_Init(void *, int);
void RotAnim_Init(void *, char *);
void OffsetAnim_Init(void *, int);
void Particle_InitModel(A *, E *);
void Particle_InitBurst(A *, E *);
void Particle_InitTrail(A *, E *);
void Vfpu_Mat4Identity(Mat4A *);
void sceVfpuMatrix4RotX(Mat4A *, Mat4A *, float);
void sceVfpuMatrix4RotY(Mat4A *, Mat4A *, float);
void sceVfpuMatrix4RotZ(Mat4A *, Mat4A *, float);
void sceVfpuQuaternionFromMatrix(void *, Mat4A *);
unsigned short RotationKeys_GetMode(char *);
int func_08956138(char *);
void Particle_UpdateRotation(A *, int, int);
}

extern "C" bool Particle_Setup(A *particle, ParticleSpawn *particleSpawn)
{
    E *e = ((E *)particleSpawn->emitter);
    Mat4A m;
    particle->time = 0.0f;
    particle->both = 0;
    if (e->particleLife) {
        particle->life = e->particleLife;
    } else {
        particle->life = 0.0f;
        particle->state |= 1;
    }
    bool b = !(e->flags2 & 6) && !(e->fC0 < 0.0f);
    particle->state = (particle->state & ~16) | ((b & 1) << 4);
    unsigned t = ((unsigned)(e->flags2 & 0x18) >> 3) & 3;
    particle->flags = (particle->flags & ~3) | t;
    particle->timeScale = 1.0f;
    if (e->timeScaleRandom)
        particle->timeScale += Random_FloatSigned() * 0.01f * e->timeScaleRandom;
    particle->fallSpeed = 0.0f;
    particle->origin = particleSpawn->origin;
    particle->position = particleSpawn->position;
    particle->velocity = particleSpawn->velocity;
    particle->parent = particleSpawn->parent;
    sceVfpuMemset(particle->spawnTimes, 0, 0x80);
    particle->spawnTimes[particleSpawn->index] = particleSpawn->time;
    particle->flags |= 0x10;
    int each = 1;
    if (e->kind == 8)
        each = 0;
    TextureAnim_Init(particle->textureAnim, e->textureKeys);
    ScaleAnim_Init(particle->scaleAnim, e->scaleKeys, each);
    SpeedAnim_Init(particle->speedAnim, e->speedKeys);
    ColorAnim_Init(particle->colorAnim, e->colorKeys);
    ForceAnim_Init(particle->forceAnim, e->forceKeys);
    RotAnim_Init(particle->rotationAnim, e->rotationKeys);
    OffsetAnim_Init(particle->offsetAnim, e->offsetKeys);
    switch (e->kind) {
    case 2:
        Particle_InitModel(particle, e);
        break;
    case 4:
        Particle_InitBurst(particle, e);
        break;
    case 5:
        Particle_InitTrail(particle, e);
        break;
    case 3:
    case 6:
    case 7:
        break;
    case -100:
        break;
    }
    Vfpu_Mat4Identity(&m);
    sceVfpuMatrix4RotX(&m, &m, particle->velocity.x);
    sceVfpuMatrix4RotY(&m, &m, particle->velocity.y);
    sceVfpuMatrix4RotZ(&m, &m, particle->velocity.z);
    sceVfpuQuaternionFromMatrix(particle->quaternion, &m);
    int n = e->kind == 1 ? 4 : RotationKeys_GetMode(e->rotationKeys);
    int r = func_08956138(e->rotationKeys);
    particle->f244 = r;
    Particle_UpdateRotation(particle, n, r);
    return true;
}
