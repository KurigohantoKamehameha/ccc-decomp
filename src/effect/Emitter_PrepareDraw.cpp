#include "game/particle.h"
#include "game/effect_context_funcs.h"
#include "game/effect_render.h"
#include "game/emitter_funcs.h"
#include "game/offset_keys_funcs.h"
#include "game/effect_render_funcs.h"
#include "game/position_keys_funcs.h"
#include "game/particle_funcs.h"
#include "game/particle_list_funcs.h"
#include "game/rotation_keys_funcs.h"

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

static __inline int HasFlag(struct Res *res)
{
    return ((unsigned int)res->flags & 0x10) >> 4;
}

void Emitter_PrepareDraw(Emitter *a0, void *a1)
{
    struct EffectRenderContext *effectRenderContext;
    struct Particle *particle;
    if (((Obj *)a0)->particleCount == 0) {
        return;
    }
    effectRenderContext = (EffectRenderContext *)EffectRender_GetContext();
    effectRenderContext->emitter = (Obj *)a0;
    effectRenderContext->pack = a1;
    effectRenderContext->mode = ((Obj *)a0)->kind;
    effectRenderContext->kind = PositionKeys_GetAttachKind((char *)(((Obj *)a0)->positionKeys));
    if (((Obj *)a0)->kind == 1) {
        effectRenderContext->space = 4;
    } else {
        effectRenderContext->space = RotationKeys_GetMode((char *)(((Obj *)a0)->rotationKeys));
    }
    effectRenderContext->follow = ((unsigned int)((Obj *)a0)->flags2 & 6) >> 1;
    effectRenderContext->noScale = (PositionKeys_GetAttachKind((char *)(((Obj *)a0)->positionKeys)) == 0x10 ||
                                       PositionKeys_GetAttachKind((char *)(((Obj *)a0)->positionKeys)) == 0x11)
                                       ? 1
                                       : 0;
    effectRenderContext->useScale = ((unsigned int)((Obj *)a0)->flags & 0x10) >> 4;
    if (((Obj *)a0)->offsetKeys) {
        effectRenderContext->ofsScale = OffsetKeys_IsScaled((char *)(((Obj *)a0)->offsetKeys));
    } else {
        effectRenderContext->ofsScale = 0;
    }
    effectRenderContext->forceVisible = ((((Obj *)a0)->flags & 8) || ((Obj *)a0)->kind == 5) ? 1 : 0;
    effectRenderContext->color =
        HasFlag((Res *)EffectContext_GetEffect()) ? ((Res *)EffectContext_GetEffect())->color : 0;
    ((Obj *)a0)->quadCount = 0;
    particle = ParticleList_First((ParticleList *)(((Obj *)a0)->particles));
    while (particle) {
        Particle_PrepareDraw(particle);
        Particle_CheckVisible(particle, (Emitter *)((Obj *)a0), 0);
        if (particle->flags & 8) {
            ((Obj *)a0)->quadCount++;
        }
        particle = ParticleList_Next((ParticleList *)(((Obj *)a0)->particles));
    }
}
}
