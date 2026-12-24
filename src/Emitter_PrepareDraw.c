#include "game/particle.h"

struct Sub {
    void *emitter;
    void *pack;
    int mode;
    int kind;
    int space;
    unsigned char follow;
    char pad15[3];
    int noScale;
    int ofsScale;
    int useScale;
    int forceVisible;
    char *color;
};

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
struct Sub *EffectRender_GetContext(void);
int PositionKeys_GetAttachKind(int);
int RotationKeys_GetMode(int);
int OffsetKeys_IsScaled(int);
struct Res *EffectContext_GetEffect(void);
struct Particle *ParticleList_First(char *);
struct Particle *ParticleList_Next(char *);
void Particle_PrepareDraw(struct Particle *);
void Particle_CheckVisible(struct Particle *, struct Obj *, int);
static __inline int HasFlag(struct Res *r) { return ((unsigned int)r->flags & 0x10) >> 4; }
void Emitter_PrepareDraw(struct Obj *a0, void *a1) {
    struct Sub *s;
    struct Particle *p;
    if (a0->particleCount == 0) {
        return;
    }
    s = EffectRender_GetContext();
    s->emitter = a0;
    s->pack = a1;
    s->mode = a0->kind;
    s->kind = PositionKeys_GetAttachKind(a0->positionKeys);
    if (a0->kind == 1) {
        s->space = 4;
    } else {
        s->space = RotationKeys_GetMode(a0->rotationKeys);
    }
    s->follow = ((unsigned int)a0->flags2 & 6) >> 1;
    s->noScale = (PositionKeys_GetAttachKind(a0->positionKeys) == 0x10 || PositionKeys_GetAttachKind(a0->positionKeys) == 0x11) ? 1 : 0;
    s->useScale = ((unsigned int)a0->flags & 0x10) >> 4;
    if (a0->offsetKeys) {
        s->ofsScale = OffsetKeys_IsScaled(a0->offsetKeys);
    } else {
        s->ofsScale = 0;
    }
    s->forceVisible = ((a0->flags & 8) || a0->kind == 5) ? 1 : 0;
    s->color = HasFlag(EffectContext_GetEffect()) ? EffectContext_GetEffect()->color : 0;
    a0->quadCount = 0;
    p = ParticleList_First(a0->particles);
    while (p) {
        Particle_PrepareDraw(p);
        Particle_CheckVisible(p, a0, 0);
        if (p->flags & 8) {
            a0->quadCount++;
        }
        p = ParticleList_Next(a0->particles);
    }
}
