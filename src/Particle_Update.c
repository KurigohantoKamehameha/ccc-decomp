#include "game/emitter.h"
#include "game/particle.h"
typedef struct Q { char p0[0x9C]; float x, y, z, ox, oy, oz; char pB4[0xC0 - 0xB4]; char sC0[0xC]; char sCC[0x10]; char sDC[0x10]; char sEC[0x20]; char s10C[0x10]; char s11C[0x24]; char s140[0x23]; unsigned char b163; char p164[0xC]; char s170[0x20]; char s190[0x14]; int f1A4; char p1A8[4]; float f1AC, f1B0, f1B4; char p1B8[0x23C - 0x1B8]; signed char f23C; char p23D[5]; short h242; } Q;


Particle *ParticlePool_Get(short); float EffectTime_GetStep(void); void EffectTime_SetParticleStep(float); int EffectTime_GetTag(void); int KeyAnim_IsConstant(void *); int func_089560B4(char *); void *EmitterPool_Get(short); int Emitter_HasParticle(void *, short); float EffectTime_GetParticleStep(void); int Trail_IsDone(int); void Trail_DropOldest(int, float); int KeyAnim_IsActive(void *); int KeyAnim_IsFlag4(void *);
void TextureAnim_Update(void *, char *); void UvAnim_Update(void *, char *); void ScaleAnim_Update(void *, char *); void SpeedAnim_Update(void *, char *); void RotAnim_Update(void *, char *); void ColorAnim_Update(void *, char *); void ForceAnim_Update(void *, char *); void OffsetAnim_Update(void *, char *); void Particle_UpdateMove(Q *, Emitter *);
void Particle_UpdateModelSpeed(Q *, Emitter *); void Particle_AddLight(Q *, Emitter *); void Particle_UpdateSpin(Q *, Emitter *); void Particle_MarkTrailDirty(Q *, Emitter *); void Particle_BuildFlare(Q *, Emitter *); void func_089497DC(Q *, Emitter *);
int func_08956144(char *); int func_08956138(char *); void Particle_UpdateRotation(Q *, int, int);
static __inline void Disp(Q *q, Emitter *o, int kind) {
    switch (kind) {
        case 2: Particle_UpdateModelSpeed(q, o); break;
        case 3: Particle_AddLight(q, o); break;
        case 4: Particle_UpdateSpin(q, o); break;
        case 5: Particle_MarkTrailDirty(q, o); break;
        case 7: Particle_BuildFlare(q, o); break;
        case 8: func_089497DC(q, o); break;
    }
}
static __inline void Disp2(Q *q, Emitter *o, int *kind) {
    switch (*kind) {
        case 2: Particle_UpdateModelSpeed(q, o); break;
        case 3: Particle_AddLight(q, o); break;
        case 4: Particle_UpdateSpin(q, o); break;
        case 5: Particle_MarkTrailDirty(q, o); break;
        case 7: Particle_BuildFlare(q, o); break;
        case 8: func_089497DC(q, o); break;
    }
}
static __inline void Disp3(Q *q, Emitter *o, short kind) {
    switch (kind) {
        case 2: Particle_UpdateModelSpeed(q, o); break;
        case 3: Particle_AddLight(q, o); break;
        case 4: Particle_UpdateSpin(q, o); break;
        case 5: Particle_MarkTrailDirty(q, o); break;
        case 7: Particle_BuildFlare(q, o); break;
        case 8: func_089497DC(q, o); break;
    }
}
static __inline void Disp4(Q *q, Emitter *o, int kind) {
    switch (kind - 2) {
        case 0: Particle_UpdateModelSpeed(q, o); break;
        case 1: Particle_AddLight(q, o); break;
        case 2: Particle_UpdateSpin(q, o); break;
        case 3: Particle_MarkTrailDirty(q, o); break;
        case 5: Particle_BuildFlare(q, o); break;
        case 6: func_089497DC(q, o); break;
    }
}
void Particle_Update(Q *q, Emitter *o)
{
    int kind;
    if (!(q->f23C & 2)) {
        Particle *t = ParticlePool_Get(q->h242);
        if (t && t->node < 0) q->h242 = -1;
        kind = o->timeKind;
        EffectTime_SetParticleStep(EffectTime_GetStep() * q->f1B0);
        if (EffectTime_GetTag() && KeyAnim_IsConstant(q->s140) && !q->b163) q->f23C &= ~1;
        if (o->flags2 & 6 && func_089560B4(o->positionKeys) == 6) {
            void *p = EmitterPool_Get(o->parentEmitter);
            if (!p || !Emitter_HasParticle(p, q->h242)) {
                q->f23C &= ~1;
                q->f1B4 = 0.0f;
            }
        }
        if (!(q->f23C & 1)) {
            q->f1B4 -= EffectTime_GetParticleStep();
            if (q->f1B4 < 0.0f && q->f1AC != 0.0f) {
                if (kind == 5 && q->b163 && !Trail_IsDone(q->f1A4)) {
                    Trail_DropOldest(q->f1A4, 1.0f);
                    goto end;
                }
                q->f23C |= 2;
                goto end;
            }
        }
        if (KeyAnim_IsActive(q->sC0)) TextureAnim_Update(q->sC0, o->textureKeys);
        if (KeyAnim_IsActive(q->sCC)) UvAnim_Update(q->sCC, o->uvKeys);
        if (KeyAnim_IsActive(q->sDC)) UvAnim_Update(q->sDC, o->uvKeys2);
        if (KeyAnim_IsActive(q->sEC)) ScaleAnim_Update(q->sEC, o->scaleKeys);
        if (KeyAnim_IsActive(q->s10C)) SpeedAnim_Update(q->s10C, o->speedKeys);
        if (KeyAnim_IsActive(q->s11C)) RotAnim_Update(q->s11C, o->rotationKeys);
        if (KeyAnim_IsActive(q->s140)) ColorAnim_Update(q->s140, o->colorKeys);
        if (KeyAnim_IsActive(q->s170) || KeyAnim_IsFlag4(q->s170)) ForceAnim_Update(q->s170, o->forceKeys);
        if (KeyAnim_IsActive(q->s190)) OffsetAnim_Update(q->s190, o->offsetKeys);
        Particle_UpdateMove(q, o);
        {
            int k = kind;
            Disp(q, o, k);
        }
        int n = 4;
        int k, m;
        if (o->timeKind != 1) n = func_08956144(o->rotationKeys);
        k = n;
        m = func_08956138(o->rotationKeys);
        if (q->f1AC == 0.0f) {
            Particle_UpdateRotation(q, k, m);
        }
        else if (n == 7) {
            if (q->x != q->ox || q->y != q->oy || q->z != q->oz) Particle_UpdateRotation(q, k, m);
        }
        else if (KeyAnim_IsActive(q->s11C)) {
            Particle_UpdateRotation(q, k, m);
        }
        q->f1AC += EffectTime_GetParticleStep();
    }
    end:;
}
