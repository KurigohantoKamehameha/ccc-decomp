#include "game/emitter.h"
#include "game/effect_render_funcs.h"
#include "game/emitter_funcs.h"
#include "game/particle_funcs.h"
#include "game/particle_list_funcs.h"
#include "game/position_keys_funcs.h"
#include "game/psp_funcs.h"

extern "C" {
void Emitter_Draw(Emitter *o, int x)
{
    Emitter_SetBlend(o);
    if (o->flags & 0x10)
        EffectRender_Begin2D();
    else
        EffectRender_Begin3D();
    if (PositionKeys_GetAttachKind((char *)o->positionKeys) == 0x12)
        sceGuSetStatus(1, 0);
    if (o->kind) {
        void *e;
        for (e = ParticleList_First(&o->particles); e; e = ParticleList_Next(&o->particles))
            Particle_Draw((Particle *)e, o, x);
    } else
        Emitter_DrawBatch(o, (void *)x);
    Emitter_DrawByKind(o, x);
}
}
