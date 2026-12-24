#include "game/particle.h"
#include "game/effect_render.h"
struct Emitter;

extern "C" {
struct Obj {
    int depthFade;
    int positionKeys;
    char pad08[0x24];
    int rotationKeys;
    int forceKeys;
    int offsetKeys;
    char pad38[0x70];
    int kind;
    char padAC[0x28];
    signed char flags;
    signed char flags2;
    char padD6[0xA];
    char particles[0xA];
    unsigned short particleCount;
    char padEC[4];
    unsigned short quadCount;
};

struct Res {
    char pad00[0x90];
    short flags;
    char pad92[0x9E];
    char color[1];
};
struct EffectRenderContext *EffectRender_GetContext(void);
int PositionKeys_GetAttachKind(int);
int RotationKeys_GetMode(int);
int OffsetKeys_IsScaled(int);
struct Res *EffectContext_GetEffect(void);
struct Particle *ParticleList_First(char *);
struct Particle *ParticleList_Next(char *);
void Particle_PrepareDraw(struct Particle *);
void Particle_CheckVisible(struct Particle *, struct Obj *, int);

static __inline int HasFlag(struct Res *r)
{
    return ((unsigned int)r->flags & 0x10) >> 4;
}

void Emitter_PrepareDraw(Emitter *a0, void *a1)
{
    struct EffectRenderContext *s;
    struct Particle *p;
    if (((Obj *)a0)->particleCount == 0) {
        return;
    }
    s = EffectRender_GetContext();
    s->emitter = (Obj *)a0;
    s->pack = a1;
    s->mode = ((Obj *)a0)->kind;
    s->kind = PositionKeys_GetAttachKind(((Obj *)a0)->positionKeys);
    if (((Obj *)a0)->kind == 1) {
        s->space = 4;
    } else {
        s->space = RotationKeys_GetMode(((Obj *)a0)->rotationKeys);
    }
    s->follow = ((unsigned int)((Obj *)a0)->flags2 & 6) >> 1;
    s->noScale =
        (PositionKeys_GetAttachKind(((Obj *)a0)->positionKeys) == 0x10 || PositionKeys_GetAttachKind(((Obj *)a0)->positionKeys) == 0x11)
            ? 1
            : 0;
    s->useScale = ((unsigned int)((Obj *)a0)->flags & 0x10) >> 4;
    if (((Obj *)a0)->offsetKeys) {
        s->ofsScale = OffsetKeys_IsScaled(((Obj *)a0)->offsetKeys);
    } else {
        s->ofsScale = 0;
    }
    s->forceVisible = ((((Obj *)a0)->flags & 8) || ((Obj *)a0)->kind == 5) ? 1 : 0;
    s->color = HasFlag(EffectContext_GetEffect()) ? EffectContext_GetEffect()->color : 0;
    ((Obj *)a0)->quadCount = 0;
    p = ParticleList_First(((Obj *)a0)->particles);
    while (p) {
        Particle_PrepareDraw(p);
        Particle_CheckVisible(p, (Obj *)a0, 0);
        if (p->flags & 8) {
            ((Obj *)a0)->quadCount++;
        }
        p = ParticleList_Next(((Obj *)a0)->particles);
    }
}
}
