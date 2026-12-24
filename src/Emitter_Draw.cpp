#include "game/emitter.h"

extern "C" {
void Emitter_SetBlend(Emitter *);
void EffectRender_Begin2D(void);
void EffectRender_Begin3D(void);
int PositionKeys_GetAttachKind(int);
void sceGuSetStatus(int, int);
void *ParticleList_First(void *);
void *ParticleList_Next(void *);
void Particle_Draw(void *, Emitter *, int);
void Emitter_DrawBatch(Emitter *, int);
void Emitter_DrawByKind(Emitter *, int);

void Emitter_Draw(Emitter *o, int x)
{
    Emitter_SetBlend(o);
    if (o->flags & 0x10)
        EffectRender_Begin2D();
    else
        EffectRender_Begin3D();
    if (PositionKeys_GetAttachKind(o->positionKeys) == 0x12)
        sceGuSetStatus(1, 0);
    if (o->kind) {
        void *e;
        for (e = ParticleList_First(((char *)&o->particles)); e; e = ParticleList_Next(((char *)&o->particles)))
            Particle_Draw(e, o, x);
    } else
        Emitter_DrawBatch(o, x);
    Emitter_DrawByKind(o, x);
}
}
