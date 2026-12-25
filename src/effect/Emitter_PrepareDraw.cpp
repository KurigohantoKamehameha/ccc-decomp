#include "game/effect.h"
#include "game/effect_context_funcs.h"
#include "game/effect_render.h"
#include "game/effect_render_funcs.h"
#include "game/emitter.h"
#include "game/emitter_funcs.h"
#include "game/offset_keys_funcs.h"
#include "game/particle.h"
#include "game/particle_funcs.h"
#include "game/particle_list_funcs.h"
#include "game/position_keys_funcs.h"
#include "game/rotation_keys_funcs.h"

extern "C" {
static __inline int HasFlag(Effect *effect)
{
    return ((unsigned int)effect->flags & 0x10) >> 4;
}

void Emitter_PrepareDraw(Emitter *emitter, void *pack)
{
    EffectRenderContext *effectRenderContext;
    Particle *particle;
    if (emitter->particles.count == 0) {
        return;
    }
    effectRenderContext = (EffectRenderContext *)EffectRender_GetContext();
    effectRenderContext->emitter = emitter;
    effectRenderContext->pack = (EffectPack *)pack;
    effectRenderContext->mode = emitter->kind;
    effectRenderContext->kind = PositionKeys_GetAttachKind((char *)emitter->positionKeys);
    if (emitter->kind == 1) {
        effectRenderContext->space = 4;
    } else {
        effectRenderContext->space = RotationKeys_GetMode((char *)emitter->rotationKeys);
    }
    effectRenderContext->follow = ((unsigned int)emitter->flags2 & 6) >> 1;
    effectRenderContext->noScale = (PositionKeys_GetAttachKind((char *)emitter->positionKeys) == 0x10 ||
                                       PositionKeys_GetAttachKind((char *)emitter->positionKeys) == 0x11)
                                       ? 1
                                       : 0;
    effectRenderContext->useScale = ((unsigned int)emitter->flags & 0x10) >> 4;
    if (emitter->offsetKeys) {
        effectRenderContext->ofsScale = OffsetKeys_IsScaled((char *)emitter->offsetKeys);
    } else {
        effectRenderContext->ofsScale = 0;
    }
    effectRenderContext->forceVisible = ((emitter->flags & 8) || emitter->kind == 5) ? 1 : 0;
    effectRenderContext->color =
        HasFlag((Effect *)EffectContext_GetEffect()) ? &((Effect *)EffectContext_GetEffect())->color : 0;
    emitter->quadCount = 0;
    particle = ParticleList_First(&emitter->particles);
    while (particle) {
        Particle_PrepareDraw(particle);
        Particle_CheckVisible(particle, emitter, 0);
        if (particle->flags & 8) {
            emitter->quadCount++;
        }
        particle = ParticleList_Next(&emitter->particles);
    }
}
}
