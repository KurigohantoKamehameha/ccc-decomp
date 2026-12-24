#include "game/vec.h"
#include "game/particle_spawn.h"
#include "game/color_anim_funcs.h"
#include "game/force_anim_funcs.h"
#include "game/offset_anim_funcs.h"
#include "game/particle_funcs.h"
#include "game/random_funcs.h"
#include "game/rot_anim_funcs.h"
#include "game/rotation_keys_funcs.h"
#include "game/scale_anim_funcs.h"
#include "game/speed_anim_funcs.h"
#include "game/texture_anim_funcs.h"
#include "game/vfpu_funcs.h"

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

struct ParticleView {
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
int func_08956138(char *);
}

extern "C" bool Particle_Setup(ParticleView *particle, ParticleSpawn *particleSpawn)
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
    sceVfpuMemset((unsigned char *)particle->spawnTimes, 0, 0x80);
    particle->spawnTimes[particleSpawn->index] = particleSpawn->time;
    particle->flags |= 0x10;
    int each = 1;
    if (e->kind == 8)
        each = 0;
    TextureAnim_Init((TextureKeyAnim *)particle->textureAnim, e->textureKeys);
    ScaleAnim_Init((ScaleKeyAnim *)particle->scaleAnim, e->scaleKeys, each);
    SpeedAnim_Init((SpeedKeyAnim *)particle->speedAnim, e->speedKeys);
    ColorAnim_Init((ColorKeyAnim *)particle->colorAnim, (void *)e->colorKeys);
    ForceAnim_Init(particle->forceAnim, (void *)e->forceKeys);
    RotAnim_Init((RotKeyAnim *)particle->rotationAnim, (int)e->rotationKeys);
    OffsetAnim_Init(particle->offsetAnim, e->offsetKeys);
    switch (e->kind) {
    case 2:
        Particle_InitModel((Particle *)particle, e);
        break;
    case 4:
        Particle_InitBurst((Particle *)particle, e);
        break;
    case 5:
        Particle_InitTrail((int)particle, e);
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
    Particle_UpdateRotation((Particle *)particle, n, r);
    return true;
}
