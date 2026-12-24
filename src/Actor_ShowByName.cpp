#include "game/actor_flag_groups.h"
#include "game/effect.h"
#include "game/actor_funcs.h"
#include "game/area_shape_funcs.h"
#include "game/field_effect_funcs.h"

extern "C" {
void Actor_ShowByName(const char *name, int enabled)
{
    Actor *actor = Actor_FindByName(name);
    if (!actor)
        return;
    if (!enabled) {
        if (actor->flags & ACTOR_UNLINKED)
            return;
        int count = FieldEffect_CountByActor((int)name);
        int i;
        for (i = 0; i < count; ++i) {
            Effect *effect = (Effect *)FieldEffect_GetByActor((int)name, i);
            if (effect && (effect->key == 0x11F4000 || effect->key == 0x11F4002))
                FieldEffect_Delete((int)effect);
        }
        ActorMgr_Unlink(actor);
        unsigned int *flags = (unsigned int *)AreaShape_FindByActor(actor);
        if (flags)
            *flags |= 1;
    } else {
        if (!(actor->flags & ACTOR_UNLINKED))
            return;
        ActorMgr_Link(actor);
        unsigned int *flags = (unsigned int *)AreaShape_FindByActor(actor);
        if (flags)
            *flags &= ~1u;
    }
}
}
