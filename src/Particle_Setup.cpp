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

extern "C" bool Particle_Setup(A *o, ParticleSpawn *p)
{
    E *e = ((E *)p->emitter);
    Mat4A m;
    o->time = 0.0f;
    o->both = 0;
    if (e->particleLife) {
        o->life = e->particleLife;
    } else {
        o->life = 0.0f;
        o->state |= 1;
    }
    bool b = !(e->flags2 & 6) && !(e->fC0 < 0.0f);
    o->state = (o->state & ~16) | ((b & 1) << 4);
    unsigned t = ((unsigned)(e->flags2 & 0x18) >> 3) & 3;
    o->flags = (o->flags & ~3) | t;
    o->timeScale = 1.0f;
    if (e->timeScaleRandom)
        o->timeScale += Random_FloatSigned() * 0.01f * e->timeScaleRandom;
    o->fallSpeed = 0.0f;
    o->origin = p->origin;
    o->position = p->position;
    o->velocity = p->velocity;
    o->parent = p->parent;
    sceVfpuMemset(o->spawnTimes, 0, 0x80);
    o->spawnTimes[p->index] = p->time;
    o->flags |= 0x10;
    int each = 1;
    if (e->kind == 8)
        each = 0;
    TextureAnim_Init(o->textureAnim, e->textureKeys);
    ScaleAnim_Init(o->scaleAnim, e->scaleKeys, each);
    SpeedAnim_Init(o->speedAnim, e->speedKeys);
    ColorAnim_Init(o->colorAnim, e->colorKeys);
    ForceAnim_Init(o->forceAnim, e->forceKeys);
    RotAnim_Init(o->rotationAnim, e->rotationKeys);
    OffsetAnim_Init(o->offsetAnim, e->offsetKeys);
    switch (e->kind) {
    case 2:
        Particle_InitModel(o, e);
        break;
    case 4:
        Particle_InitBurst(o, e);
        break;
    case 5:
        Particle_InitTrail(o, e);
        break;
    case 3:
    case 6:
    case 7:
        break;
    case -100:
        break;
    }
    Vfpu_Mat4Identity(&m);
    sceVfpuMatrix4RotX(&m, &m, o->velocity.x);
    sceVfpuMatrix4RotY(&m, &m, o->velocity.y);
    sceVfpuMatrix4RotZ(&m, &m, o->velocity.z);
    sceVfpuQuaternionFromMatrix(o->quaternion, &m);
    int n = e->kind == 1 ? 4 : RotationKeys_GetMode(e->rotationKeys);
    int r = func_08956138(e->rotationKeys);
    o->f244 = r;
    Particle_UpdateRotation(o, n, r);
    return true;
}
