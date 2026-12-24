#include "game/emitter.h"
#include "game/particle.h"
#include "game/color_anim_funcs.h"
#include "game/effect_time_funcs.h"
#include "game/emitter_funcs.h"
#include "game/emitter_pool_funcs.h"
#include "game/force_anim_funcs.h"
#include "game/key_anim_funcs.h"
#include "game/offset_anim_funcs.h"
#include "game/particle_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/position_keys_funcs.h"
#include "game/rot_anim_funcs.h"
#include "game/rotation_keys_funcs.h"
#include "game/scale_anim_funcs.h"
#include "game/speed_anim_funcs.h"
#include "game/texture_anim_funcs.h"
#include "game/trail_funcs.h"
#include "game/uv_anim_funcs.h"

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

int func_08956138(char *);

static __inline void Disp(Q *q, Emitter *o, int kind)
{
    switch (kind) {
    case 2:
        Particle_UpdateModelSpeed((Particle *)q, o);
        break;
    case 3:
        Particle_AddLight((Particle *)q, o);
        break;
    case 4:
        Particle_UpdateSpin((Particle *)q, o);
        break;
    case 5:
        Particle_MarkTrailDirty((Particle *)q, o);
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
        Particle_UpdateModelSpeed((Particle *)q, o);
        break;
    case 3:
        Particle_AddLight((Particle *)q, o);
        break;
    case 4:
        Particle_UpdateSpin((Particle *)q, o);
        break;
    case 5:
        Particle_MarkTrailDirty((Particle *)q, o);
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
        Particle_UpdateModelSpeed((Particle *)q, o);
        break;
    case 3:
        Particle_AddLight((Particle *)q, o);
        break;
    case 4:
        Particle_UpdateSpin((Particle *)q, o);
        break;
    case 5:
        Particle_MarkTrailDirty((Particle *)q, o);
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
        Particle_UpdateModelSpeed((Particle *)q, o);
        break;
    case 1:
        Particle_AddLight((Particle *)q, o);
        break;
    case 2:
        Particle_UpdateSpin((Particle *)q, o);
        break;
    case 3:
        Particle_MarkTrailDirty((Particle *)q, o);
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
        Particle *t = (Particle *)ParticlePool_Get(((Q *)q)->parent);
        if (t && t->node < 0)
            ((Q *)q)->parent = -1;
        kind = o->kind;
        EffectTime_SetParticleStep(EffectTime_GetStep() * ((Q *)q)->timeScale);
        if (EffectTime_GetTag() && KeyAnim_IsConstant((KeyAnim *)(((Q *)q)->colorAnim)) && !((Q *)q)->alpha)
            ((Q *)q)->state &= ~1;
        if (o->flags2 & 6 && PositionKeys_GetAttachKind((char *)o->positionKeys) == 6) {
            void *p = (void *)EmitterPool_Get(o->parentEmitter);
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
            TextureAnim_Update((TextureKeyAnim *)(((Q *)q)->textureAnim), (int)((char *)o->textureKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Q *)q)->sCC)))
            UvAnim_Update(((Q *)q)->sCC, (int)((char *)o->uvKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Q *)q)->sDC)))
            UvAnim_Update(((Q *)q)->sDC, (int)((char *)o->uvKeys2));
        if (KeyAnim_IsActive((KeyAnim *)(((Q *)q)->scaleAnim)))
            ScaleAnim_Update((ScaleKeyAnim *)(((Q *)q)->scaleAnim), (int)((char *)o->scaleKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Q *)q)->speedAnim)))
            SpeedAnim_Update((SpeedKeyAnim *)(((Q *)q)->speedAnim), (int)((char *)o->speedKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Q *)q)->rotationAnim)))
            RotAnim_Update((RotKeyAnim *)(((Q *)q)->rotationAnim), (int)((char *)o->rotationKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Q *)q)->colorAnim)))
            ColorAnim_Update(((Q *)q)->colorAnim, (int)((char *)o->colorKeys));
        if (KeyAnim_IsActive((KeyAnim *)(((Q *)q)->forceAnim)) || KeyAnim_IsFlag4((KeyAnim *)(((Q *)q)->forceAnim)))
            ForceAnim_Update((ForceKeyAnim *)(((Q *)q)->forceAnim), (char *)o->forceKeys);
        if (KeyAnim_IsActive((KeyAnim *)(((Q *)q)->offsetAnim)))
            OffsetAnim_Update(((Q *)q)->offsetAnim, (int)((char *)o->offsetKeys));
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
}
